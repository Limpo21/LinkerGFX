// ============================================================
//  LinkerGFX — <DrawFigures.h>
//  Copyright (c) 2026 Limpo21 (github.com/Limpo21)
//
//  License: LinkerGFX Non-Commercial / Open-Source Dual License
//  Based on PolyForm Noncommercial 1.0.0
//  Non-Commercial Use: free for education, hobby, research.
//  Commercial Use: open-source the entire product under this
//  license OR obtain a written license from the author.
//  Full text: see LICENSE (Russian) and LICENSE.en (English).
//  Do not remove this header.
// ============================================================

#pragma once
#if defined(TFT_PLATFORM_NO_ARDUINO)
    #include <stdint.h>
    #include <stddef.h>
    #include <string.h>
    #include <stdarg.h>
#else
    #include <Arduino.h>
#endif

#if PUSH_BUFFER
template<typename Display>
void TFT_Base<Display>::PushBuffer(int16_t x, int16_t y, int16_t w, int16_t h, const uint16_t* buf565, int16_t srcStride) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0 || srcStride <= 0) return;

    int16_t skipX = 0;
    int16_t skipY = 0;

    if (x < 0) { skipX = -x; w += x; x = 0; }
    if (y < 0) { skipY = -y; h += y; y = 0; }

    if (x + w > _currentWidth)  w = _currentWidth  - x;
    if (y + h > _currentHeight) h = _currentHeight - y;

    if (w <= 0 || h <= 0) return;

    _display.t.csLow();
    _display.setWindow(x, y, x + w - 1, y + h - 1);
    _display.t.dcHigh();

    
    // (int32_t) — чтобы на AVR (int = 16 бит) не было переполнения
    // при skipY * srcStride > 32767. На ESP32 int = 32 бита, каст безвреден.
    const uint16_t* ptr = buf565 + ((int32_t)skipY * srcStride) + skipX;

    if (_display.t.HAS_BUF_TRANSFER) {
        uint8_t chunk[64];
        for (int16_t j = 0; j < h; j++) {
            const uint16_t* row = ptr;
            int16_t remaining = w;
            while (remaining > 0) {
                int16_t n = (remaining > 32) ? 32 : remaining;
                for (int16_t i = 0; i < n; i++) {
                    uint16_t c = row[i];
                    chunk[2*i]   = (uint8_t)(c >> 8);
                    chunk[2*i+1] = (uint8_t)(c & 0xFF);
                }
                _display.t.spiTransferBuf(chunk, (size_t)n * 2);
                row += n;
                remaining -= n;
            }
            ptr += srcStride;
        }
    } else {
        for (int16_t j = 0; j < h; j++) {
            const uint16_t* row = ptr;
            for (int16_t i = 0; i < w; i++) {
                uint16_t c = *row++;
                _display.t.spiTransfer((uint8_t)(c >> 8));
                _display.t.spiTransfer((uint8_t)(c & 0xFF));
            }
            ptr += srcStride;
        }
    }

    _display.t.csHigh();
    _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
}
#endif

#if TFT_USE_PATCH
template<typename Display>
void TFT_Base<Display>::snapshotPatch(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t fill565) {
    // (нестабильно, лучше не использовать) — экспериментальный patch-буфер.
    if (w <= 0 || h <= 0) return;

    if (w > PATCH_MAX_W) w = PATCH_MAX_W;
    if (h > PATCH_MAX_H) h = PATCH_MAX_H;
    _bgX = x; _bgY = y; _bgW = w; _bgH = h;

    uint32_t total = (uint32_t)w * h;
    for (uint32_t i = 0; i < total; i++) _bgBuf[i] = fill565;
}

template<typename Display>
void TFT_Base<Display>::restorePatch() {
    if (_bgW <= 0 || _bgH <= 0) return;

    _display.t.csLow();
    _display.setWindow(_bgX, _bgY, _bgX + _bgW - 1, _bgY + _bgH - 1);
    _display.t.dcHigh();
    
    uint32_t total = (uint32_t)_bgW * _bgH;
    uint16_t* p = _bgBuf;

    if (_display.t.HAS_BUF_TRANSFER) {
        uint8_t chunk[64];
        while (total > 0) {
            uint16_t n = (total > 32) ? 32 : total;
            for (uint16_t i = 0; i < n; i++) {
                uint16_t c = p[i];
                chunk[2*i]   = (uint8_t)(c >> 8);
                chunk[2*i+1] = (uint8_t)(c & 0xFF);
            }
            _display.t.spiTransferBuf(chunk, (size_t)n * 2);
            p += n;
            total -= n;
        }
    } else {
        while (total--) {
            uint16_t c = *p++;
            _display.t.spiTransfer((uint8_t)(c >> 8));
            _display.t.spiTransfer((uint8_t)(c & 0xFF));
        }
    }
    _display.t.csHigh();

    _bgW = _bgH = 0;
}

template<typename Display>
void TFT_Base<Display>::SnapshotBg(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color) {
    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8)  & 0xFF;
    uint8_t b =  color        & 0xFF;
    uint16_t c565 = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
    snapshotPatch(x, y, w, h, c565);
}

template<typename Display>
void TFT_Base<Display>::RestoreBg() {
    restorePatch();
}
#endif

template<typename Display>
void TFT_Base<Display>::drawPixelRaw(int16_t x, int16_t y, uint16_t color) {
    if (!_initialized) return;

    // Отсекаем отрицательные координаты (было багом: uint16_t -5 → 65531)
    if (x < 0 || y < 0) return;

    #if PUSH_BUFFER
    if (_bufPtr != nullptr) {
        bufferPixel(x, y, color);
        return;
    }
    #endif

    // Отсекаем выход за правый/нижний край
    if (x >= _currentWidth || y >= _currentHeight) return;

    _display.t.csLow();
    _display.setWindow((uint16_t)x, (uint16_t)y, (uint16_t)x, (uint16_t)y);
    _display.writePixels(&color, 1);
    _display.t.csHigh();

    _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
}

template<typename Display>
void TFT_Base<Display>::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    if (!_initialized || w <= 0) return;
    if (y < 0 || y >= _currentHeight) return;
    if (x < 0) { w += x; x = 0; }
    if (x + w > _currentWidth) w = _currentWidth - x;
    if (w <= 0) return;

    _display.t.csLow();
    _display.setWindow(x, y, x + w - 1, y);
    _display.writeFill(color, (uint32_t)w);
    _display.t.csHigh();
}

template<typename Display>
void TFT_Base<Display>::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    if (!_initialized || h <= 0) return;
    if (x < 0 || x >= _currentWidth) return;
    if (y < 0) { h += y; y = 0; }
    if (y + h > _currentHeight) h = _currentHeight - y;
    if (h <= 0) return;

    _display.t.csLow();
    _display.setWindow(x, y, x, y + h - 1);
    _display.writeFill(color, (uint32_t)h);
    _display.t.csHigh();
}
#if TFT_USE_OVAL_ROTATION
template<typename Display>
void TFT_Base<Display>::drawOvalThin(int16_t x0, int16_t y0, int16_t w, int16_t h, uint8_t thickness, uint16_t color) {
    if (w <= 0 || h <= 0) return;
    if (thickness == 0) thickness = 1;

    int16_t half = thickness / 2;

    auto drawThickPixel = [&](int16_t px, int16_t py) {
        int16_t x1 = px - half;
        int16_t y1 = py - half;
        int16_t x2 = x1 + thickness - 1;
        int16_t y2 = y1 + thickness - 1;

        if (x1 < 0) x1 = 0;
        if (y1 < 0) y1 = 0;
        if (x2 >= _currentWidth)  x2 = _currentWidth - 1;
        if (y2 >= _currentHeight) y2 = _currentHeight - 1;
        if (x1 > x2 || y1 > y2) return;

        _display.t.csLow();
        _display.setWindow(x1, y1, x2, y2);
        _display.writeFill(color, (uint32_t)(x2 - x1 + 1) * (y2 - y1 + 1));
        _display.t.csHigh();
    };

    int16_t a = w / 2;
    int16_t b = h / 2;

    // ОВАЛ (w != h) — Брезенхем для эллипсов (как в uGFX)
    long a2 = (long)a * a;
    long b2 = (long)b * b;
    long err = b2 - (2L * b - 1) * a2;

    int16_t dx = 0;
    int16_t dy = b;

    do {
        drawThickPixel(x0 + dx, y0 + dy);
        drawThickPixel(x0 - dx, y0 + dy);
        drawThickPixel(x0 - dx, y0 - dy);
        drawThickPixel(x0 + dx, y0 - dy);

        long e2 = 2L * err;

        if (e2 < (2L * dx + 1) * b2) {
            dx++;
            err += (2L * dx + 1) * b2;
        }
        if (e2 > -(2L * dy - 1) * a2) {
            dy--;
            err -= (2L * dy - 1) * a2;
        }
    } while (dy >= 0);
}
#endif // TFT_USE_OVAL_ROTATION

inline void rotatePointAroundCenter(float& px, float& py, float cx, float cy, float angle_deg) {
    float rad = angle_deg * 3.14159265f / 180.0f;
    float c = cosf(rad);
    float s = sinf(rad);
    float x = px - cx;
    float y = py - cy;
    px = x * c - y * s + cx;
    py = x * s + y * c + cy;
}

template<typename Display>
void TFT_Base<Display>::drawRectThin(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
    if (w <= 0 || h <= 0) return;
    drawFastHLine(x, y, w, color);
    drawFastHLine(x, y + h - 1, w, color);
    drawFastVLine(x, y + 1, h - 2, color);
    drawFastVLine(x + w - 1, y + 1, h - 2, color);
}

template<typename Display>
void TFT_Base<Display>::drawLineThin(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
    int16_t steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) { int16_t t; t=x0; x0=y0; y0=t; t=x1; x1=y1; y1=t; }
    if (x0 > x1) { int16_t t; t=x0; x0=x1; x1=t; t=y0; y0=y1; y1=t; }

    int16_t dx = x1 - x0;
    int16_t dy = abs(y1 - y0);
    int16_t err = dx / 2;
    int16_t ystep = (y0 < y1) ? 1 : -1;

    for (; x0 <= x1; x0++) {
        if (steep) drawPixelRaw(y0, x0, color);
        else       drawPixelRaw(x0, y0, color);
        err -= dy;
        if (err < 0) { y0 += ystep; err += dx; }
    }
}
/*
#if TFT_USE_TRIANGLE_ROTATION

template<typename Display>
void TFT_Base<Display>::drawLineRound(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, uint8_t radius, uint32_t color) {
    // 1. Рисуем линию
    DrawLine((uint16_t)x0, (uint16_t)y0, (uint16_t)x1, (uint16_t)y1, thickness, color);

    // 2. Рисуем залитые круги на концах (радиус = radius, а не thickness/2)
    if (radius > 0) {
        // DrawCircle (заливка) — диаметр = 2 * radius
        DrawCircle(x0, y0, radius * 2, radius * 2, 0, color);
        DrawCircle(x1, y1, radius * 2, radius * 2, 0, color);
    }
}

#endif
*/

template<typename Display>
void TFT_Base<Display>::DrawClear(uint32_t color) {
    if (!_initialized) return;

    uint16_t c565 = rgb888_to_565(color);

    _bgColor888 = color;
    _bgColor    = c565;

    _display.t.csLow();
    _display.setWindow(0, 0, (uint16_t)(_currentWidth - 1), (uint16_t)(_currentHeight - 1));
    _display.writeFill(c565, (uint32_t)_currentWidth * _currentHeight);
    _display.t.csHigh();

    _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
}

#if TFT_FIGURE_LINE
template<typename Display>
void TFT_Base<Display>::DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint8_t thickness, uint32_t color) {
    if (!_initialized) return;
    if (thickness == 0) thickness = 1;

    if (y1 == y2) {
        int16_t x = (x1 < x2) ? x1 : x2;
        int16_t w = abs((int)x2 - (int)x1) + 1;
        FillRect(x, (int16_t)y1 - thickness / 2, w, thickness, color);
        return;
    }
    if (x1 == x2) {
        int16_t y = (y1 < y2) ? y1 : y2;
        int16_t h = abs((int)y2 - (int)y1) + 1;
        FillRect((int16_t)x1 - thickness / 2, y, thickness, h, color);
        return;
    }

    uint16_t c565 = rgb888_to_565(color);

    if (thickness == 1) {
        drawLineThin((int16_t)x1, (int16_t)y1, (int16_t)x2, (int16_t)y2, c565);
        return;
    }

    int16_t x0 = (int16_t)x1, y0 = (int16_t)y1;
    int16_t xEnd = (int16_t)x2, yEnd = (int16_t)y2;

    int16_t steep = abs(yEnd - y0) > abs(xEnd - x0);
    if (steep) { int16_t t; t=x0; x0=y0; y0=t; t=xEnd; xEnd=yEnd; yEnd=t; }
    if (x0 > xEnd) { int16_t t; t=x0; x0=xEnd; xEnd=t; t=y0; y0=yEnd; yEnd=t; }

    int16_t dx = xEnd - x0;
    int16_t dy = abs(yEnd - y0);
    int16_t err = dx / 2;
    int16_t ystep = (y0 < yEnd) ? 1 : -1;
    int16_t half = thickness / 2;

    for (; x0 <= xEnd; x0++) {
        if (steep) FillRect(y0 - half, x0 - half, thickness, thickness, color);
        else       FillRect(x0 - half, y0 - half, thickness, thickness, color);
        err -= dy;
        if (err < 0) { y0 += ystep; err += dx; }
    }
}
#endif

#if TFT_FIGURE_RECT
template<typename Display>
void TFT_Base<Display>::FillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color) {
    if (!_initialized) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > _currentWidth)  w = _currentWidth  - x;
    if (y + h > _currentHeight) h = _currentHeight - y;
    if (w <= 0 || h <= 0) return;

    uint16_t c565 = rgb888_to_565(color);

    #if PUSH_BUFFER
if (_bufPtr != nullptr) {
    for (int16_t py = y; py < y + h; py++)
        for (int16_t px = x; px < x + w; px++)
            bufferPixel(px, py, c565);
    return;
}
#endif

    // Обычная отрисовка на экран
    _display.t.csLow();
    _display.setWindow(x, y, x + w - 1, y + h - 1);
    _display.writeFill(c565, (uint32_t)w * h);
    _display.t.csHigh();
}

template<typename Display>
void TFT_Base<Display>::LineRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t thickness, uint32_t color) {
    if (w <= 0 || h <= 0) return;
    if (thickness == 0) thickness = 1;

    uint16_t c565 = rgb888_to_565(color);

    for (uint8_t i = 0; i < thickness; i++) {
        int16_t wi = w - 2*i, hi = h - 2*i;
        if (wi <= 0 || hi <= 0) break;
        drawRectThin(x + i, y + i, wi, hi, c565);
    }
}

template<typename Display>
void TFT_Base<Display>::LineRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color) {
    LineRect(x, y, w, h, 1, color);   // толщина по умолчанию 1
}
#endif

#if TFT_FIGURE_TRIANGLE
template<typename Display>
void TFT_Base<Display>::FillTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint32_t color) {
    if (!_initialized) return;
    
    int16_t minY = min(y1, min(y2, y3));
    int16_t maxY = max(y1, max(y2, y3));

    uint16_t c565 = rgb888_to_565(color);

    for (int16_t scanY = minY; scanY <= maxY; scanY++) {
        float startX = 9999, endX = -9999;

        int16_t xs[3] = {x1, x2, x3};
        int16_t ys[3] = {y1, y2, y3};
        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3;
            if ((ys[i] <= scanY && ys[j] > scanY) || (ys[j] <= scanY && ys[i] > scanY)) {
                float t = (float)(scanY - ys[i]) / (ys[j] - ys[i]);
                float ix = xs[i] + t * (xs[j] - xs[i]);
                if (ix < startX) startX = ix;
                if (ix > endX)   endX = ix;
            }
        }

        int16_t sX = (int16_t)startX;
        int16_t eX = (int16_t)endX;

        if (sX <= eX) {
            _display.t.csLow();
            _display.setWindow(sX, scanY, eX, scanY);
            _display.writeFill(c565, eX - sX + 1);
            _display.t.csHigh();
        }
    }
}

template<typename Display>
void TFT_Base<Display>::LineTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, uint32_t color) {
    DrawLine(x1, y1, x2, y2, thickness, color);
    DrawLine(x2, y2, x3, y3, thickness, color);
    DrawLine(x3, y3, x1, y1, thickness, color);
}
#endif

#if TFT_FIGURE_CIRCLE
template<typename Display>
void TFT_Base<Display>::FillCircle(int16_t x0, int16_t y0, int16_t radius, uint32_t color) {
    if (!_initialized) return;
    if (radius <= 0) return;

    uint16_t c565 = rgb888_to_565(color);

    for (int16_t dy = -radius; dy <= radius; dy++) {
        int32_t r2 = (int32_t)radius * radius;
        int32_t num = r2 - (int32_t)dy * dy;
        if (num < 0) continue;
        int32_t dx = 0;
        while ((dx + 1) * (dx + 1) <= num) dx++;

        _display.t.csLow();
        _display.setWindow(x0 - dx, y0 + dy, x0 + dx, y0 + dy);
        _display.writeFill(c565, 2 * dx + 1);
        _display.t.csHigh();
    }
}

template<typename Display>
void TFT_Base<Display>::LineCircle(int16_t x, int16_t y, int16_t radius, uint8_t thickness, uint32_t color) {
    if (!_initialized) return;
    if (radius <= 0) return;
    if (thickness == 0) thickness = 1;

    int16_t half = thickness / 2;
    uint16_t c565 = rgb888_to_565(color);

    auto drawThickPixel = [&](int16_t px, int16_t py) {
        int16_t x1 = px - half;
        int16_t y1 = py - half;
        int16_t x2 = x1 + thickness - 1;
        int16_t y2 = y1 + thickness - 1;

        if (x1 < 0) x1 = 0;
        if (y1 < 0) y1 = 0;
        if (x2 >= _currentWidth)  x2 = _currentWidth - 1;
        if (y2 >= _currentHeight) y2 = _currentHeight - 1;
        if (x1 > x2 || y1 > y2) return;

        _display.t.csLow();
        _display.setWindow(x1, y1, x2, y2);
        _display.writeFill(c565, (uint32_t)(x2 - x1 + 1) * (y2 - y1 + 1));
        _display.t.csHigh();
    };

    int16_t xx = 0, yy = radius;
    int16_t f = 1 - radius;
    int16_t ddF_x = 1;
    int16_t ddF_y = -2 * radius;

    drawThickPixel(x, y + yy);
    drawThickPixel(x, y - yy);
    drawThickPixel(x + yy, y);
    drawThickPixel(x - yy, y);

    while (xx < yy) {
        if (f >= 0) { yy--; ddF_y += 2; f += ddF_y; }
        xx++; ddF_x += 2; f += ddF_x;

        drawThickPixel(x + xx, y + yy);
        drawThickPixel(x - xx, y + yy);
        drawThickPixel(x + xx, y - yy);
        drawThickPixel(x - xx, y - yy);
        drawThickPixel(x + yy, y + xx);
        drawThickPixel(x - yy, y + xx);
        drawThickPixel(x + yy, y - xx);
        drawThickPixel(x - yy, y - xx);
    }
}
#endif

//=============================== продвинутые фигуры =====================================
#if TFT_FIGURE_RECT
#if TFT_USE_RECT_ROTATION
template<typename Display>
void TFT_Base<Display>::FillRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, int16_t angle, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;

    uint16_t c565 = rgb888_to_565(color);
    float hw = w / 2.0f;
    float hh = h / 2.0f;

    float x[4] = { -hw,  hw, hw, -hw };
    float y[4] = { -hh, -hh, hh,  hh };

    for (int i = 0; i < 4; i++) {
        rotatePointAroundCenter(x[i], y[i], 0, 0, angle);
        x[i] += cx;
        y[i] += cy;
    }

    int16_t minY = INT16_MAX, maxY = INT16_MIN;
    for (int i = 0; i < 4; i++) {
        if ((int16_t)y[i] < minY) minY = (int16_t)y[i];
        if ((int16_t)y[i] > maxY) maxY = (int16_t)y[i];
    }
    if (minY > maxY) return;
    #if PUSH_BUFFER
    if (_bufPtr != nullptr) {
        for (int16_t scanY = minY; scanY <= maxY; scanY++) {
            if (scanY < 0 || scanY >= _bufH) continue;
            int16_t startX = 32767, endX = -32768;
            for (int i = 0; i < 4; i++) {
                int j = (i + 1) % 4;
                float y1 = y[i], y2 = y[j], x1 = x[i], x2 = x[j];
                if ((y1 <= scanY && y2 > scanY) || (y2 <= scanY && y1 > scanY)) {
                    float t = (scanY - y1) / (y2 - y1);
                    float intersectX = x1 + t * (x2 - x1);
                    if ((int16_t)intersectX < startX) startX = (int16_t)intersectX;
                    if ((int16_t)intersectX > endX)   endX = (int16_t)intersectX;
                }
            }
            if (startX <= endX) {
                if (startX < 0) startX = 0;
                if (endX >= _bufW) endX = _bufW - 1;
                if (startX <= endX) {
                    uint16_t* row = _bufPtr + scanY * _bufW;
                    for (int16_t px = startX; px <= endX; px++) row[px] = c565;
                }
            }
        }
        return;
    }
    #endif
    for (int16_t scanY = minY; scanY <= maxY; scanY++) {
        int16_t startX = 32767, endX = -32768;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            float y1 = y[i], y2 = y[j];
            float x1 = x[i], x2 = x[j];
            if ((y1 <= scanY && y2 > scanY) || (y2 <= scanY && y1 > scanY)) {
                float t = (scanY - y1) / (y2 - y1);
                float intersectX = x1 + t * (x2 - x1);
                if ((int16_t)intersectX < startX) startX = (int16_t)intersectX;
                if ((int16_t)intersectX > endX)   endX = (int16_t)intersectX;
            }
        }
        if (startX <= endX) {
            drawFastHLine(startX, scanY, endX - startX + 1, c565);
        }
    }
}

template<typename Display>
void TFT_Base<Display>::LineRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;

    float hw = w / 2.0f;
    float hh = h / 2.0f;

    float x[4] = { -hw,  hw, hw, -hw };
    float y[4] = { -hh, -hh, hh,  hh };

    for (int i = 0; i < 4; i++) {
        rotatePointAroundCenter(x[i], y[i], 0, 0, angle);
        x[i] += cx;
        y[i] += cy;
    }
    for (int i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        DrawLine((uint16_t)x[i], (uint16_t)y[i], (uint16_t)x[j], (uint16_t)y[j], thickness, color);
    }
}

template<typename Display>
void TFT_Base<Display>::FillRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, int16_t angle, uint8_t radius, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;

    if (radius == 0) {
        FillRectRot(cx, cy, w, h, angle, color);
        return;
    }

    uint16_t c565 = rgb888_to_565(color);
    float hw = w / 2.0f;
    float hh = h / 2.0f;
    float r = (float)radius;

    float rad = angle * 3.14159265f / 180.0f;
    float c = cosf(rad);
    float s = sinf(rad);

    int16_t max_r = (int16_t)(sqrtf(hw*hw + hh*hh)) + 2;

    for (int16_t dy = -max_r; dy <= max_r; dy++) {
        for (int16_t dx = -max_r; dx <= max_r; dx++) {
            float fx = dx, fy = dy;
            float nx = fx * c + fy * s;
            float ny = -fx * s + fy * c;

            if (fabsf(nx) <= hw && fabsf(ny) <= hh) {
                bool inCorner = false;
                if (nx < -hw + r && ny < -hh + r) {
                    if ((nx - (-hw + r))*(nx - (-hw + r)) + (ny - (-hh + r))*(ny - (-hh + r)) > r*r) inCorner = true;
                } else if (nx > hw - r && ny < -hh + r) {
                    if ((nx - (hw - r))*(nx - (hw - r)) + (ny - (-hh + r))*(ny - (-hh + r)) > r*r) inCorner = true;
                } else if (nx < -hw + r && ny > hh - r) {
                    if ((nx - (-hw + r))*(nx - (-hw + r)) + (ny - (hh - r))*(ny - (hh - r)) > r*r) inCorner = true;
                } else if (nx > hw - r && ny > hh - r) {
                    if ((nx - (hw - r))*(nx - (hw - r)) + (ny - (hh - r))*(ny - (hh - r)) > r*r) inCorner = true;
                }

                if (!inCorner) {
                    drawPixelRaw(cx + dx, cy + dy, c565);
                }
            }
        }
    }
}

template<typename Display>
void TFT_Base<Display>::LineRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint8_t radius, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;

    if (radius == 0) {
        LineRectRot(cx, cy, w, h, thickness, angle, color);
        return;
    }

    float hw = w / 2.0f;
    float hh = h / 2.0f;
    float r = (float)radius;
    if (r > hw) r = hw;
    if (r > hh) r = hh;

    float rad = angle * 3.14159265f / 180.0f;
    float c = cosf(rad);
    float s = sinf(rad);

    auto drawLineRot = [&](float x0, float y0, float x1, float y1) {
        float nx0 = x0 * c - y0 * s;
        float ny0 = x0 * s + y0 * c;
        float nx1 = x1 * c - y1 * s;
        float ny1 = x1 * s + y1 * c;
        DrawLine((uint16_t)(cx + nx0), (uint16_t)(cy + ny0), 
                 (uint16_t)(cx + nx1), (uint16_t)(cy + ny1), thickness, color);
    };

    drawLineRot(-hw + r, -hh, hw - r, -hh);
    drawLineRot(-hw + r, hh, hw - r, hh);
    drawLineRot(-hw, -hh + r, -hw, hh - r);
    drawLineRot(hw, -hh + r, hw, hh - r);

    for (float deg = 0; deg < 90; deg += 1.0f) {
        float rad_deg = deg * 3.14159265f / 180.0f;
        float next_rad_deg = (deg + 1.0f) * 3.14159265f / 180.0f;
        float x0 = r * cosf(rad_deg);
        float y0 = r * sinf(rad_deg);
        float x1 = r * cosf(next_rad_deg);
        float y1 = r * sinf(next_rad_deg);

        drawLineRot(hw - r + x0, -hh + r - y0, hw - r + x1, -hh + r - y1);
        drawLineRot(-hw + r - x0, -hh + r - y0, -hw + r - x1, -hh + r - y1);
        drawLineRot(hw - r + x0, hh - r + y0, hw - r + x1, hh - r + y1);
        drawLineRot(-hw + r - x0, hh - r + y0, -hw + r - x1, hh - r + y1);
    }
}
#endif // TFT_USE_RECT_ROTATION
#endif // TFT_FIGURE_RECT

#if TFT_FIGURE_CIRCLE
#if TFT_USE_OVAL_ROTATION

template<typename Display>
void TFT_Base<Display>::FillOval(int16_t x0, int16_t y0, int16_t w, int16_t h, int16_t angle, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;
    angle %= 360;
    if (angle < 0) angle += 360;

    // Приводим к диапазону [0, 180) — эллипс симметричен относительно 180°
    if (angle >= 180) angle -= 180;


    // Общий случай: сканируем bounding box, проверяем попадание в повёрнутый эллипс.
    // Матрица поворота согласована с LineOval:
    //   nx = fx*c - fy*s
    //   ny = fx*s + fy*c
    const float a = w / 2.0f;
    const float b = h / 2.0f;
    const float rad = angle * 3.14159265f / 180.0f;
    const float c = cosf(rad);
    const float s = sinf(rad);
    const float inv_a2 = 1.0f / (a * a);
    const float inv_b2 = 1.0f / (b * b);

    const int16_t max_r = (int16_t)(sqrtf(a * a + b * b)) + 1;
    const uint16_t c565 = rgb888_to_565(color);

    for (int16_t dy = -max_r; dy <= max_r; dy++) {
        const float fy = (float)dy;
        for (int16_t dx = -max_r; dx <= max_r; dx++) {
            const float fx = (float)dx;
            const float nx = fx * c - fy * s;
            const float ny = fx * s + fy * c;
            if (nx * nx * inv_a2 + ny * ny * inv_b2 <= 1.0f) {
                drawPixelRaw(x0 + dx, y0 + dy, c565);
            }
        }
    }
}

template<typename Display>
void TFT_Base<Display>::LineOval(int16_t x0, int16_t y0, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint32_t color) {
    if (!_initialized) return;
    if (w <= 0 || h <= 0) return;
    if (thickness == 0) thickness = 1;

    angle %= 360;
    if (angle < 0) angle += 360;

    const float a = w / 2.0f;
    const float b = h / 2.0f;
    const float rad = angle * 3.14159265f / 180.0f;
    const float c = cosf(rad);
    const float s = sinf(rad);
    
    // Симметричное смещение толщины вокруг точки контура
    const int16_t half_lo = (int16_t)((thickness - 1) / 2);
    const uint16_t c565 = rgb888_to_565(color);

    // Адаптивный шаг: не реже ~0.5 px по дуге, чтобы не было дыр при больших радиусах
    const float max_r = sqrtf(a * a + b * b);
    float step_deg = (max_r > 0.5f) ? (180.0f / (3.14159265f * max_r)) : 1.0f;
    if (step_deg > 1.0f)  step_deg = 1.0f;
    if (step_deg < 0.05f) step_deg = 0.05f;

    // Кэш предыдущей точки для заливки непрерывного контура
    int16_t prev_px = 0, prev_py = 0;
    bool have_prev = false;

    // Один проход по 360° — рисуем «шаг» как квадрат thickness×thickness
    if (step_deg > 1.0f)  step_deg = 1.0f;
    if (step_deg < 0.05f) step_deg = 0.05f;

    for (float deg = 0.0f; deg < 360.0f; deg += step_deg) {
        const float r_rad = deg * 3.14159265f / 180.0f;
        const float fx = a * cosf(r_rad);
        const float fy = b * sinf(r_rad);

        // Та же матрица, что в FillOval: nx = fx*c - fy*s; ny = fx*s + fy*c
        const float nx = fx * c - fy * s;
        const float ny = fx * s + fy * c;

        const int16_t px = x0 + (int16_t)lroundf(nx);
        const int16_t py = y0 + (int16_t)lroundf(ny);

        // Пропускаем дубликаты (актуально при малом шаге и маленьких радиусах)
        if (have_prev && px == prev_px && py == prev_py) continue;
        prev_px = px;
        prev_py = py;
        have_prev = true;

        int16_t x1 = px - half_lo;
        int16_t y1 = py - half_lo;
        int16_t x2 = x1 + thickness - 1;
        int16_t y2 = y1 + thickness - 1;
        
        #if PUSH_BUFFER
        if (_bufPtr != nullptr) {
            for (int16_t by = y1; by <= y2; by++) {
            int16_t ly = by - _bufOffsetY;
                if (ly < 0 || ly >= _bufH) continue;
                uint16_t* row = _bufPtr + ly * _bufW;
                for (int16_t bx = x1; bx <= x2; bx++) {
                    int16_t lx = bx - _bufOffsetX;
                    if (lx < 0 || lx >= _bufW) continue;
                    row[lx] = c565;
                }
            }
        } else {
            if (x1 < 0) x1 = 0;
            if (y1 < 0) y1 = 0;
            if (x2 >= _currentWidth)  x2 = _currentWidth - 1;
            if (y2 >= _currentHeight) y2 = _currentHeight - 1;
            if (x1 > x2 || y1 > y2) continue;

            _display.t.csLow();
            _display.setWindow(x1, y1, x2, y2);
            _display.writeFill(c565, (uint32_t)(x2 - x1 + 1) * (y2 - y1 + 1));
            _display.t.csHigh();
        }
        #endif
        
    }
}

#endif // TFT_USE_OVAL_ROTATION
#endif // TFT_FIGURE_CIRCLE

#if TFT_FIGURE_TRIANGLE
#if TFT_USE_TRIANGLE_ROTATION
template<typename Display>
void TFT_Base<Display>::LineTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, int16_t angle, uint32_t color) {
    if (!_initialized) return;

    float cx = (x1 + x2 + x3) / 3.0f;
    float cy = (y1 + y2 + y3) / 3.0f;

    float fx[3] = { (float)x1, (float)x2, (float)x3 };
    float fy[3] = { (float)y1, (float)y2, (float)y3 };
    
    for (int i = 0; i < 3; i++) {
        rotatePointAroundCenter(fx[i], fy[i], cx, cy, angle);
    }

    DrawLine((uint16_t)fx[0], (uint16_t)fy[0], (uint16_t)fx[1], (uint16_t)fy[1], thickness, color);
    DrawLine((uint16_t)fx[1], (uint16_t)fy[1], (uint16_t)fx[2], (uint16_t)fy[2], thickness, color);
    DrawLine((uint16_t)fx[2], (uint16_t)fy[2], (uint16_t)fx[0], (uint16_t)fy[0], thickness, color);
}

template<typename Display>
void TFT_Base<Display>::FillTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t angle, uint32_t color) {
    if (!_initialized) return;
    
    float cx = (x1 + x2 + x3) / 3.0f;
    float cy = (y1 + y2 + y3) / 3.0f;

    float fx[3] = { (float)x1, (float)x2, (float)x3 };
    float fy[3] = { (float)y1, (float)y2, (float)y3 };

    for (int i = 0; i < 3; i++) {
        rotatePointAroundCenter(fx[i], fy[i], cx, cy, angle);
    }

    int16_t minY = INT16_MAX, maxY = INT16_MIN;
    for (int i = 0; i < 3; i++) {
        int16_t y_px = (int16_t)fy[i];
        if (y_px < minY) minY = y_px;
        if (y_px > maxY) maxY = y_px;
    }
    if (minY > maxY) return;

    uint16_t c565 = rgb888_to_565(color);

    for (int16_t scanY = minY; scanY <= maxY; scanY++) {
        float startX = 9999.0f, endX = -9999.0f;

        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3;
            float ya = fy[i], yb = fy[j];
            float xa = fx[i], xb = fx[j];

            if ((ya <= scanY && yb > scanY) || (yb <= scanY && ya > scanY)) {
                float t = (scanY - ya) / (yb - ya);
                float intersectX = xa + t * (xb - xa);
                if (intersectX < startX) startX = intersectX;
                if (intersectX > endX)   endX = intersectX;
            }
        }

        if (startX <= endX) {
            int16_t sX = (int16_t)startX;
            int16_t eX = (int16_t)endX;

            #if PUSH_BUFFER
            if (_bufPtr != nullptr) {
                if (scanY >= 0 && scanY < _bufH) {
                    if (sX < 0) sX = 0;
                    if (eX >= _bufW) eX = _bufW - 1;
                    if (sX <= eX) {
                        uint16_t* row = _bufPtr + scanY * _bufW;
                        for (int16_t px = sX; px <= eX; px++) {
                            row[px] = c565;
                        }
                    }
                }
            } else 
            #endif
            {
                drawFastHLine(sX, scanY, eX - sX + 1, c565);
            }
        }
    }
}
/*
// пока в разработке не использовать !
template<typename Display>
void TFT_Base<Display>::FillTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t angle, uint8_t radius, uint32_t color) {
    if (!_initialized) return;
    if (radius == 0) {
        FillTriangleRot(x1, y1, x2, y2, x3, y3, angle, color);
        return;
    }
    
    // Центр масс
    float cx = (x1 + x2 + x3) / 3.0f;
    float cy = (y1 + y2 + y3) / 3.0f;

    float fx[3] = { (float)x1, (float)x2, (float)x3 };
    float fy[3] = { (float)y1, (float)y2, (float)y3 };

    // Поворот
    for (int i = 0; i < 3; i++) {
        rotatePointAroundCenter(fx[i], fy[i], cx, cy, angle);
    }

    // Ограничивающий прямоугольник
    int16_t minY = INT16_MAX, maxY = INT16_MIN;
    for (int i = 0; i < 3; i++) {
        int16_t y_px = (int16_t)fy[i];
        if (y_px < minY) minY = y_px;
        if (y_px > maxY) maxY = y_px;
    }
    if (minY > maxY) return;

    uint16_t c565 = rgb888_to_565(color);

    // Scanline
    for (int16_t scanY = minY; scanY <= maxY; scanY++) {
        float startX = 9999.0f, endX = -9999.0f;

        for (int i = 0; i < 3; i++) {
            int j = (i + 1) % 3;
            float ya = fy[i], yb = fy[j];
            float xa = fx[i], xb = fx[j];

            if ((ya <= scanY && yb > scanY) || (yb <= scanY && ya > scanY)) {
                float t = (scanY - ya) / (yb - ya);
                float intersectX = xa + t * (xb - xa);
                if (intersectX < startX) startX = intersectX;
                if (intersectX > endX)   endX = intersectX;
            }
        }

        if (startX <= endX) {
            int16_t sX = (int16_t)startX;
            int16_t eX = (int16_t)endX;
            
            // Проверка на скругление (для каждой точки на scanline)
            for (int16_t px = sX; px <= eX; px++) {
                // Проверяем расстояние до всех трёх вершин
                bool inCorner = false;
                for (int i = 0; i < 3; i++) {
                    float dx = px - fx[i];
                    float dy = scanY - fy[i];
                    if (dx*dx + dy*dy < radius*radius) {
                        inCorner = true;
                        break;
                    }
                }
                
                if (!inCorner) {
                    #if PUSH_BUFFER
                    if (_bufPtr != nullptr) {
                        if (scanY >= 0 && scanY < _bufH && px >= 0 && px < _bufW) {
                            _bufPtr[scanY * _bufW + px] = c565;
                        }
                    } else 
                    #endif 
                    {
                        // Отрисовка на экран (по одному пикселю, т.к. могут быть выколотые углы)
                        drawPixelRaw(px, scanY, c565);
                    }
                }
            }
        }
    }
}

template<typename Display>
void TFT_Base<Display>::DrawTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, int16_t angle, uint8_t radius, uint32_t color) {
    if (!_initialized) return;
    
    if (radius == 0) {
        DrawTriangleRot(x1, y1, x2, y2, x3, y3, thickness, angle, color);
        return;
    }

    // Центр масс (для определения "наружу")
    float cx_mid = (x1 + x2 + x3) / 3.0f;
    float cy_mid = (y1 + y2 + y3) / 3.0f;

    float fx[3] = { (float)x1, (float)x2, (float)x3 };
    float fy[3] = { (float)y1, (float)y2, (float)y3 };
    
    for (int i = 0; i < 3; i++) {
        rotatePointAroundCenter(fx[i], fy[i], cx_mid, cy_mid, angle);
    }

    float r = (float)radius;

    // 1. Рисуем три линии с отступом от вершин
    for (int i = 0; i < 3; i++) {
        int j = (i + 1) % 3;
        
        float dx = fx[j] - fx[i];
        float dy = fy[j] - fy[i];
        float len = sqrtf(dx*dx + dy*dy);
        
        if (len < 2.0f * r) continue;
        
        float nx = dx / len;
        float ny = dy / len;
        
        float sx = fx[i] + nx * r;
        float sy = fy[i] + ny * r;
        float ex = fx[j] - nx * r;
        float ey = fy[j] - ny * r;
        
        DrawLine((uint16_t)sx, (uint16_t)sy, (uint16_t)ex, (uint16_t)ey, thickness, color);
    }
    
    // 2. Рисуем дуги в углах
    for (int i = 0; i < 3; i++) {
        int prev = (i + 2) % 3;
        int next = (i + 1) % 3;
        
        // Векторы от вершины к соседям
        float v1x = fx[prev] - fx[i];
        float v1y = fy[prev] - fy[i];
        float len1 = sqrtf(v1x*v1x + v1y*v1y);
        if (len1 == 0) continue;
        v1x /= len1; v1y /= len1;
        
        float v2x = fx[next] - fx[i];
        float v2y = fy[next] - fy[i];
        float len2 = sqrtf(v2x*v2x + v2y*v2y);
        if (len2 == 0) continue;
        v2x /= len2; v2y /= len2;
        
        // Угол между векторами
        float cos_angle = v1x * v2x + v1y * v2y;
        if (cos_angle > 1.0f) cos_angle = 1.0f;
        if (cos_angle < -1.0f) cos_angle = -1.0f;
        
        float half_angle = acosf(cos_angle) / 2.0f;
        float sin_half = sinf(half_angle);
        if (sin_half < 1e-6f) continue;
        
        // Расстояние от вершины до центра дуги
        float d = r / sin_half;
        
        // Биссектриса (внутрь)
        float bx = v1x + v2x;
        float by = v1y + v2y;
        float blen = sqrtf(bx*bx + by*by);
        if (blen < 1e-6f) continue;
        bx /= blen; by /= blen;
        
        // НАПРАВЛЯЕМ НАРУЖУ (от центра масс)
        if ((fx[i] - cx_mid) * bx + (fy[i] - cy_mid) * by < 0) {
            bx = -bx;
            by = -by;
        }
        
                // Центр дуги (СМЕЩЁН ВНУТРЬ, но дуга будет снаружи)
        float centerX = fx[i] - bx * d;
        float centerY = fy[i] - by * d;
        
        // Углы для дуги
        float a1 = atan2f(fy[prev] - centerY, fx[prev] - centerX);
        float a2 = atan2f(fy[next] - centerY, fx[next] - centerX);
        
        // Нормализуем углы (теперь a1 - a2, чтобы развернуть дугу)
        float diff = a1 - a2; 
        while (diff > M_PI) diff -= 2 * M_PI;
        while (diff < -M_PI) diff += 2 * M_PI;
        
        // Рисуем дугу
        int steps = max(2, (int)(abs(diff) * 10));
        float prevX = centerX + r * cosf(a2); // начинаем с a2
        float prevY = centerY + r * sinf(a2);
        
        for (int s = 1; s <= steps; s++) {
            float t = (float)s / steps;
            float a = a2 + diff * t; // идем к a1
            float px = centerX + r * cosf(a);
            float py = centerY + r * sinf(a);
            DrawLine((uint16_t)prevX, (uint16_t)prevY, (uint16_t)px, (uint16_t)py, thickness, color);
            prevX = px;
            prevY = py;
        }
    }
}
*/
#endif // TFT_USE_TRIANGLE_ROTATION
#endif // TFT_FIGURE_TRIANGLE
