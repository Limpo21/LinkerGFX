
// ============================================================
//  LinkerGFX — <DrawPrintf.h>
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

// ============================================================
//  DrawPrintf — глифы, символы, DrawPrintf (с фоном и без).
//  Работает через Display (без CS внутри — CS держит TFT_Base).
// ============================================================

#ifndef TFT_MAX_GLYPH_W
#define TFT_MAX_GLYPH_W 6
#endif

#ifndef TFT_USE_DRAWPRINTF
#define TFT_USE_DRAWPRINTF 1
#endif



// ============================================================
//  drawGlyph — УМНЫЙ (сам понимает, как рисовать: окно или линии)
// ============================================================
template<typename Display>
void TFT_Base<Display>::drawGlyph(int16_t x, int16_t y, const uint8_t* bmp, uint8_t w, int size) {
    if (!_initialized || !bmp || w == 0 || size <= 0 || w > TFT_MAX_GLYPH_W) return;

    uint8_t cols[TFT_MAX_GLYPH_W];
    for (uint8_t i = 0; i < w; i++) cols[i] = pgm_read_byte(&bmp[i]);

    // ============================================================
    //  РЕЖИМ 3 и 4: активен внешний буфер (_bufPtr != nullptr)
    //  Пишем ТОЛЬКО в буфер, экран не трогаем вообще.
    //  _maskedText == true  → пропускаем bg-пиксели (прозрачно)
    //  _maskedText == false → пишем и fg, и bg (непрозрачно)
    // ============================================================
    #if TFT_USE_LITE_SPRITE
if (_bufPtr != nullptr) {
    for (int row = 0; row < 7; row++) {
        uint8_t bitMask = 1 << (6 - row);
        for (int dy = 0; dy < size; dy++) {
            int16_t py = y + row * size + dy;
            for (int col = 0; col < w; col++) {
                bool fg = (cols[col] & bitMask) != 0;
                if (_maskedText && !fg) continue; // Пропускаем нули (прозрачность)
                uint16_t color = fg ? _currentColor : _bgColor;
                for (int dx = 0; dx < size; dx++) {
                    bufferPixel(x + col * size + dx, py, color);
                }
            }
            // Закраска зазора только для непрозрачного текста
            if (!_maskedText) {
                for (int dx = 0; dx < size; dx++) {
                    bufferPixel(x + w * size + dx, py, _bgColor);
                }
            }
        }
    }
    return;
}
#endif

        // ============================================================
    //  РЕЖИМ 2: прозрачный БЕЗ буфера — только линии букв
    // ============================================================
    if (_maskedText) {
        for (int row = 0; row < 7; row++) {
            uint8_t bitMask = 1 << (6 - row);
            int16_t py = y + row * size;
            for (int col = 0; col < w; col++) {
                if (cols[col] & bitMask) {
                    int startX = x + col * size;
                    int len = 0;
                    while (col < w && (cols[col] & bitMask)) {
                        len += size;
                        col++;
                    }
                    for (int dy = 0; dy < size; dy++) {
                        drawFastHLine(startX, py + dy, len, _currentColor);
                    }
                    col--;
                }
            }
        }
        return;
    }

    // ============================================================
    //  РЕЖИМ 1: непрозрачный БЕЗ буфера — постолбцово, CS на весь глиф
    //  Один setWindow + один пакет на столбец. Буфер 14*size байт.
    // ============================================================
    int16_t x2 = x + ((w + 1) * size) - 1; // +1 столбец для зазора
    int16_t y2 = y + (7 * size) - 1;
    if (x < 0 || y < 0 || x2 >= _currentWidth || y2 >= _currentHeight) return;

    if (size > 10) size = 10;   
    uint8_t colBuf[14 * 10];

    _display.t.csLow();

    for (int col = 0; col < w + 1; col++) { // +1 для зазора
        // Если это зазор, bits = 0 (все пиксели фоновые)
        uint8_t bits = (col < w) ? cols[col] : 0; 

        int16_t idx = 0;
        for (int row = 0; row < 7; row++) {
            uint16_t color = (bits & (1 << (6 - row))) ? _currentColor : _bgColor;
            for (int dy = 0; dy < size; dy++) {
                for (int dx = 0; dx < size; dx++) {
                    colBuf[2*idx]   = (uint8_t)(color >> 8);
                    colBuf[2*idx+1] = (uint8_t)(color & 0xFF);
                    idx++;
                }
            }
        }

        int16_t cx1 = x + col * size;
        int16_t cy1 = y;
        int16_t cx2 = cx1 + size - 1;
        int16_t cy2 = cy1 + 7 * size - 1;
        if (cx1 < 0 || cy1 < 0 || cx2 >= _currentWidth || cy2 >= _currentHeight) continue;

        _display.setWindow((uint16_t)cx1, (uint16_t)cy1, (uint16_t)cx2, (uint16_t)cy2);
        _display.t.dcHigh();

        if (_display.t.HAS_BUF_TRANSFER) {
            _display.t.spiTransferBuf(colBuf, (size_t)idx * 2);
        } else {
            for (int16_t i = 0; i < idx; i++) {
                _display.t.spiTransfer(colBuf[2*i]);
                _display.t.spiTransfer(colBuf[2*i+1]);
            }
        }
    }

    _display.t.csHigh();
    _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
    
}

// ============================================================
//  DrawPrintf — 4 перегрузки (с фоном и без, с размером и без)
// ============================================================
#if TFT_USE_DRAWPRINTF

// 1. Без размера, без цветов (Дефолт: белый на черном)
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, 1, format, args, 0xFFFFFF, 0x000000); // Жестко задаем белый/черный
    va_end(args);
}

// 2. С размером, без цветов
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, int fontSize, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, fontSize, format, args, 0xFFFFFF, 0x000000);
    va_end(args);
}

// 3. Без размера, с явными цветами
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, uint32_t textColor, uint32_t bgColor, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, 1, format, args, textColor, bgColor);
    va_end(args);
}

// 4. С размером, с явными цветами
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, int fontSize, uint32_t textColor, uint32_t bgColor, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, fontSize, format, args, textColor, bgColor);
    va_end(args);
}


#if TFT_USE_TEXT_SPRITE
// 5. Прозрачный (текущий цвет текста, размер 1)
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, uint32_t bgColor, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, 1, format, args, _currentColor888, bgColor);
    va_end(args);
}

// 6. Прозрачный (текущий цвет текста, кастомный размер)
template<typename Display>
void TFT_Base<Display>::DrawPrintf(int16_t x, int16_t y, int fontSize, uint32_t bgColor, const char* format, ...) {
    va_list args; va_start(args, format);
    drawPrintfImpl(x, y, fontSize, format, args, _currentColor888, bgColor);
    va_end(args);
}
#endif

#endif // TFT_USE_DRAWPRINTF