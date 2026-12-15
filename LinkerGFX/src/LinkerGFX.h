// ============================================================
//  LinkerGFX — <LinkerGFX.h>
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
#ifndef LINKERGFX_H
#define LINKERGFX_H

// ============================================================
//  LinkerGFX — главный заголовок библиотеки
// ============================================================
//
//  Архитектура:
//    Linker_Port.h      — контракты Transport + Display
//    ST7735_Driver.h    — TFT_Display_ST7735<Transport>
//    TFT_Driver_AVR.h   — AVRDriver (Transport для AVR)
//    CompilingIF.h      — конфигурация (TFT_* макросы)
//    TFT_Font.cpp       — данные шрифтов
//    DrawFigures.h      — примитивы (линии, фигуры, PushBuffer)
//    DrawPrintf.h       — глифы, DrawPrintf
//    TFT_Printf.h       — текст, UTF-8, printf
//    SetRotation.h      — поворот
//    LinkerGFX.h        — этот файл: TFT_Base<Display> + сборка
//
//  TFT_Base<Display> НЕ знает про SPI/CS/ST7735. Он работает через
//  контракт Display: setWindow, writePixels, writeFill, initSequence,
//  initStep, initStepDelay, setRotation, madctlFor. CS дёргает TFT_Base
//  через _display.t.csLow()/csHigh() — один раз на пакет (скорость).
// ============================================================

// ============================================================
//  ПЛАТФОРМА
// ============================================================
#if defined(ARDUINO_ARCH_AVR) || defined(__AVR__)
    #define TFT_PLATFORM_AVR 1
#elif defined(ESP32)
    #define TFT_PLATFORM_ESP32 1
#elif defined(ARDUINO_ARCH_STM32) || defined(STM32F4) || defined(USE_HAL_DRIVER)
    #define TFT_PLATFORM_STM32 1
#elif defined(ARDUINO)
    #define TFT_PLATFORM_ARDUINO 1
#else
    #define TFT_PLATFORM_BARE 1
#endif

// Общий флаг для платформ, не использующих Arduino.h
#if defined(TFT_PLATFORM_BARE) || defined(TFT_PLATFORM_STM32)
    #define TFT_PLATFORM_NO_ARDUINO 1
#endif

// ============================================================
//  БАЗОВЫЕ ВКЛЮЧЕНИЯ
// ============================================================
#if defined(TFT_PLATFORM_NO_ARDUINO)
    #include <stdint.h>
    #include <stddef.h>
    #include <string.h>
    #include <stdarg.h>
    #include <math.h>    // для cosf/sinf в DrawFigures
    #include <stdlib.h>  // для abs
#else
    #include <Arduino.h>
#endif
#include <stdarg.h>

#include "CompilingIF.h"
#include "Linker_Port.h"

// ============================================================
//  PROGMEM / pgm_read_* FALLBACK (для BARE/ESP32/STM32)
// ============================================================
#if !defined(PROGMEM)
    #define PROGMEM
#endif

#if !defined(pgm_read_byte)
    #define pgm_read_byte(addr) (*(const uint8_t*)(addr))
#endif
#if !defined(pgm_read_word)
    #define pgm_read_word(addr) (*(const uint16_t*)(addr))
#endif
#if !defined(pgm_read_dword)
    #define pgm_read_dword(addr) (*(const uint32_t*)(addr))
#endif
#if !defined(pgm_read_ptr)
    #define pgm_read_ptr(addr) (*(void* const*)(addr))
#endif
#if !defined(memcpy_P)
    #define memcpy_P memcpy
#endif


// ============================================================
//  ШРИФТЫ (extern)
// ============================================================
extern const uint8_t format_font3x7[][3] PROGMEM;
extern const uint8_t format_font4x7[][4] PROGMEM;
extern const uint8_t format_font5x7[][5] PROGMEM;
extern const uint8_t format_font6x7[][6]  PROGMEM;

extern const uint8_t en_font3x7[][3]  PROGMEM;
extern const uint8_t en_font4x7[][4] PROGMEM;
extern const uint8_t en_font5x7[][5] PROGMEM;
extern const uint8_t en_font6x7[][6]  PROGMEM;

#if TFT_USE_RUSSIAN
extern const uint8_t ru_font3x7[][3]  PROGMEM;
extern const uint8_t ru_font4x7[][4] PROGMEM;
extern const uint8_t ru_font5x7[][5] PROGMEM;
extern const uint8_t ru_font6x7[][6]   PROGMEM;
#endif

struct TFTGlyphRef {
    const uint8_t* bmp;
    uint8_t        w;
};
TFTGlyphRef TFT_GetGlyphByID(uint8_t id);

// Вспомогательная функция конвертации RGB888 -> RGB565
inline uint16_t rgb888_to_565(uint32_t color) {
    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8)  & 0xFF;
    uint8_t b =  color        & 0xFF;
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

// ============================================================
//  TFT_Base<Display> — стыковочный узел графики
// ============================================================
template<typename Display>
class TFT_Base {
    static_assert(linker::has_W<Display>::value,             "no W");
    static_assert(linker::has_H<Display>::value,             "no H");
    static_assert(linker::has_t_ref<Display>::value,         "no t");
    static_assert(linker::has_initSequence<Display>::value,  "no initSequence");
    static_assert(linker::has_initStep<Display>::value,      "no initStep");
    static_assert(linker::has_initStepDelay<Display>::value, "no initStepDelay");
    static_assert(linker::has_setWindow<Display>::value,     "no setWindow");
    static_assert(linker::has_writePixels<Display>::value,   "no writePixels");
    static_assert(linker::has_writeFill<Display>::value,     "no writeFill");
    static_assert(linker::has_setRotation<Display>::value,   "no setRotation");
    static_assert(linker::has_madctlFor<Display>::value,     "no madctlFor");
    // ---- compile-time проверка контракта Display ----
    static_assert(linker::is_display<Display>::value,
        "Display does not satisfy Linker_Port contract: "
        "need W, H, t, initSequence, initStep, initStepDelay, setWindow, "
        "writePixels, writeFill, setRotation, madctlFor");

private:

    Display _display;
    
    bool     _initialized;
    uint16_t _currentColor;
    uint32_t _currentColor888;
    uint16_t _bgColor;
    uint32_t _bgColor888;

    uint8_t  _rotation;
    int16_t  _currentWidth;
    int16_t  _currentHeight;

    #if TFT_USE_VERTICAL_TEXT
    bool _verticalText;
    #endif
    
    int16_t _bufOffsetX = 0;
    int16_t _bufOffsetY = 0;
    
    #if TFT_USE_LITE_SPRITE
    

    uint16_t* _liteBuf = nullptr;      // буфер (выделяет пользователь)
    int16_t   _liteW = 0, _liteH = 0;
    int16_t   _liteX = 0, _liteY = 0;  // положение на экране
    bool      _liteActive = false;
    #endif

    bool _maskedText;
    
    uint16_t* _bufPtr = nullptr;
    int16_t   _bufW = 0;
    int16_t   _bufH = 0;
    
    uint8_t  _initStep;
    uint32_t _initTimer;
    uint16_t _initDelay;

    int16_t _lastX1, _lastY1, _lastX2, _lastY2;
    
    
#if TFT_USE_PATCH
    static const int16_t PATCH_MAX_W = 40;
    static const int16_t PATCH_MAX_H = 12;
    uint16_t _bgBuf[PATCH_MAX_W * PATCH_MAX_H];
    int16_t  _bgX, _bgY, _bgW, _bgH;
    void snapshotPatch(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t fill565);
    void restorePatch();
#endif

    // --- низкий уровень (через Display) ---
    void drawPixelRaw(int16_t x, int16_t y, uint16_t color);

    // --- быстрые линии ---
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);

    // --- тонкие примитивы ---
    #if TFT_USE_OVAL_ROTATION
    void drawOvalThin(int16_t x0, int16_t y0, int16_t w, int16_t h, uint8_t thickness, uint16_t color);
    #endif
    void drawRectThin(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void drawLineThin(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);

    // --- текст ---
    const uint8_t* getGlyph(char c, uint8_t& w);
    void drawGlyph(int16_t x, int16_t y, const uint8_t* bmp, uint8_t w, int size);
    void drawGlyphMasked(int16_t x, int16_t y, const uint8_t* bmp, uint8_t w, int size);
    void drawChar(int16_t& x, int16_t& y, char c, int size);
    void drawNumber(int16_t& x, int16_t& y, long value, int size);

#if TFT_UTF8_SUPPORT
    uint16_t utf8ToUnicode(const char*& str);
    const uint8_t* getGlyphUnicode(uint16_t unicode, uint8_t& w);
#endif

    // --- printf ---
    struct FormatSpec {
        bool    leftAlign, plusSign, spaceSign, zeroPad, altForm;
        bool    hasPrecision;
        uint8_t width, precision;
        char    length;
        char    type;
    };
    const char* parseFormat(const char* p, FormatSpec& spec);
    void drawSpec(int16_t& x, int16_t& y, int size, const FormatSpec& spec, va_list& args);
    void drawPrintfImpl(int16_t x, int16_t y, int fontSize, const char* format, va_list& args, uint32_t textColor, uint32_t bgColor);
    void drawNumberInt  (int16_t& x, int16_t& y, int size, long value, const FormatSpec& spec);
#if TFT_PRINTF_UINT
    void drawNumberUInt (int16_t& x, int16_t& y, int size, unsigned long value, const FormatSpec& spec);
#endif
#if TFT_PRINTF_HEX
    void drawNumberHex  (int16_t& x, int16_t& y, int size, unsigned long value, const FormatSpec& spec, bool upper);
#endif
#if TFT_PRINTF_OCT
    void drawNumberOct  (int16_t& x, int16_t& y, int size, unsigned long value, const FormatSpec& spec);
#endif
#if TFT_PRINTF_BIN
    void drawNumberBin  (int16_t& x, int16_t& y, int size, unsigned long value, const FormatSpec& spec);
#endif
#if TFT_PRINTF_FLOAT
    void drawNumberFloat(int16_t& x, int16_t& y, int size, double value, const FormatSpec& spec);
#endif
#if TFT_PRINTF_STRING
    void drawString     (int16_t& x, int16_t& y, int size, const char* s, const FormatSpec& spec);
#endif
#if TFT_USE_TRIANGLE_ROTATION
    void drawLineRound(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, uint8_t radius, uint32_t color);
#endif
    uint8_t formatIntToBuf (char* buf, long value, const FormatSpec& spec, uint8_t base, bool upper);
    uint8_t formatUIntToBuf(char* buf, unsigned long uv, bool negative, const FormatSpec& spec, uint8_t base, bool upper);
    void advanceCursor(int16_t& x, int16_t& y, int size, uint8_t glyphW);

public:
    template<typename... Args>
    TFT_Base(Args&&... args) : _display{static_cast<Args&&>(args)...} {
        _initialized     = false;
        _currentColor    = 0xFFFF;
        _currentColor888 = 0xFFFFFF;
        _bgColor         = 0x0000;
        _bgColor888      = 0x000000;
        _rotation        = 0;
        _currentWidth    = (int16_t)Display::W;
        _currentHeight   = (int16_t)Display::H;
        #if TFT_USE_VERTICAL_TEXT
        _verticalText = false;
        #endif
        _maskedText      = false;
        _initStep        = 0;
        _initTimer       = 0;
        _initDelay       = 0;
        
        _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
#if TFT_USE_PATCH
        _bgX = _bgY = _bgW = _bgH = 0;
#endif


};
    
    #if TFT_USE_VERTICAL_TEXT
    void SetVerticalText(bool v) { _verticalText = v; }
    #endif

    bool begin();
    bool update();
    bool StatusDisplay() { return _initialized; }
    bool SetRotation(uint8_t rotation); 

    // --- Базовые функции ---
    void DrawClear(uint32_t color);
    void DrawPixel(uint16_t x, uint16_t y);
    
#if PUSH_BUFFER
    void PushBuffer(int16_t x, int16_t y, int16_t w, int16_t h, const uint16_t* buf565, int16_t srcStride);
#endif

    // ============================================================
    //  API ДЛЯ СПРАЙТОВ
    // ============================================================
    void bufferPixel(int16_t x, int16_t y, uint16_t color) {
    int16_t bx = x - _bufOffsetX;
    int16_t by = y - _bufOffsetY;
    if (bx >= 0 && bx < _bufW && by >= 0 && by < _bufH)
        _bufPtr[by * _bufW + bx] = color;
    }

#if TFT_USE_LITE_SPRITE

// buf — буфер размером w*h, выделяет пользователь (статический массив)
void LiteSprite(uint16_t* buf, int16_t x, int16_t y, int16_t w, int16_t h) {
    // Защита от nullptr и некорректных размеров:
    // без этого цикл очистки писал бы по нулевому указателю (краш)
    // или за границы при отрицательных w/h.
    if (!buf || w <= 0 || h <= 0) return;

    _liteBuf = buf;
    _liteW = w; _liteH = h;
    _liteX = x; _liteY = y;
    _liteActive = true;

    // Направляем вывод в буфер
    _bufPtr = buf; _bufW = w; _bufH = h;
    _bufOffsetX = x; _bufOffsetY = y;

    // Очистить буфер (пользователь может сразу рисовать фон)
    for (int i = 0; i < w * h; i++) buf[i] = _bgColor;
}

void LiteSpriteEnd() {
    if (!_liteActive) return;
    _bufPtr = nullptr;
    _liteActive = false;
    PushBuffer(_liteX, _liteY, _liteW, _liteH, _liteBuf, _liteW);
}

#endif

    // --- Фигуры ---
#if TFT_FIGURE_LINE
    void DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint8_t thickness, uint32_t color);
#endif

#if TFT_FIGURE_RECT
    void FillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color);
    void LineRect(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color);
    void LineRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t thickness, uint32_t color);
    #if TFT_USE_RECT_ROTATION
    void FillRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, int16_t angle, uint32_t color);
    void LineRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint32_t color);
    void FillRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, int16_t angle, uint8_t radius, uint32_t color);
    void LineRectRot(int16_t cx, int16_t cy, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint8_t radius, uint32_t color);
    #endif
#endif

#if TFT_FIGURE_TRIANGLE
    void FillTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint32_t color);
    void LineTriangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, uint32_t color);
    #if TFT_USE_TRIANGLE_ROTATION
    void FillTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t angle, uint32_t color);
    void LineTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, int16_t angle, uint32_t color);
    void FillTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t angle, uint8_t radius, uint32_t color);
    void LineTriangleRot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, uint8_t thickness, int16_t angle, uint8_t radius, uint32_t color);
    #endif
#endif

#if TFT_FIGURE_CIRCLE
    void FillCircle(int16_t x, int16_t y, int16_t radius, uint32_t color);
    void LineCircle(int16_t x, int16_t y, int16_t radius, uint8_t thickness, uint32_t color);
    #if TFT_USE_OVAL_ROTATION
    void FillOval(int16_t x, int16_t y, int16_t w, int16_t h, int16_t angle, uint32_t color);
    void LineOval(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t thickness, int16_t angle, uint32_t color);
    #endif
#endif

#if TFT_USE_DRAWPRINTF
    void DrawPrintf(int16_t x, int16_t y, const char* format, ...);
    void DrawPrintf(int16_t x, int16_t y, int fontSize, const char* format, ...);
    void DrawPrintf(int16_t x, int16_t y, uint32_t textColor, uint32_t bgColor, const char* format, ...);
    void DrawPrintf(int16_t x, int16_t y, int fontSize, uint32_t textColor, uint32_t bgColor, const char* format, ...);
    #if TFT_USE_TEXT_SPRITE
    void DrawPrintf(int16_t x, int16_t y, uint32_t bgColor, const char* format, ...);
    void DrawPrintf(int16_t x, int16_t y, int fontSize, uint32_t bgColor, const char* format, ...);
    #endif
#endif

    // --- Патч-буфер ---
#if TFT_USE_PATCH
    void SnapshotBg(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t color);
    void RestoreBg();
#endif
};

// ============================================================
//  begin() / update() — реализация (бывший TFT_INIT.h)
//  Режимы: 0 = блокирующий, 1 = неблокирующий (millis),
//          2 = ручной.
// ============================================================

#if TFT_INIT_MODE == 0
template<typename Display>
bool TFT_Base<Display>::begin() {
    _display.t.spiInit();
    _display.t.csLow();
    _display.initSequence();
    _display.t.csHigh();

    _initialized = true;
    if (_rotation % 2 == 0) {
        _currentWidth  = (int16_t)Display::W;
        _currentHeight = (int16_t)Display::H;
    } else {
        _currentWidth  = (int16_t)Display::H;
        _currentHeight = (int16_t)Display::W;
    }
    DrawClear(0x000000);
    return true;
}

template<typename Display>
bool TFT_Base<Display>::update() {
    return _initialized;
}
#endif // TFT_INIT_MODE == 0

#if TFT_INIT_MODE == 1
template<typename Display>
bool TFT_Base<Display>::begin() {
    _display.t.spiInit();
    _initStep  = 0;
    _initTimer = _display.t.millis();
    _initDelay = 0;
    return update();
}

template<typename Display>
bool TFT_Base<Display>::update() {
    if (_initialized) return true;

    uint32_t now = _display.t.millis();
    if (now - _initTimer < _initDelay) return false;

    _display.t.csLow();
    bool done = _display.initStep(_initStep);
    _display.t.csHigh();

    _initDelay = _display.initStepDelay(_initStep);
    _initStep++;
    _initTimer = now;

    if (done) {
        _initialized = true;
        if (_rotation % 2 == 0) {
            _currentWidth  = (int16_t)Display::W;
            _currentHeight = (int16_t)Display::H;
        } else {
            _currentWidth  = (int16_t)Display::H;
            _currentHeight = (int16_t)Display::W;
        }
        DrawClear(0x000000);
    }
    return _initialized;
}
#endif // TFT_INIT_MODE == 1

#if TFT_INIT_MODE == 2
template<typename Display>
bool TFT_Base<Display>::begin() {
    _display.t.spiInit();
    _initStep = 0;
    return false;
}

template<typename Display>
bool TFT_Base<Display>::update() {
    return _initialized;
}
#endif // TFT_INIT_MODE == 2

// ============================================================
//  РЕАЛИЗАЦИИ (включаются в конце, как TFTr.h делал)
// ============================================================
#include "DrawFigures.h"
#include "DrawPrintf.h"
#include "SetRotation.h"
#include "TFT_Printf.h"

#endif // LINKERGFX_H
