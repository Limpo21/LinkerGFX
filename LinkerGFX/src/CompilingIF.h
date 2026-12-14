// ============================================================
//  LinkerGFX — <CompilingIF.h>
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

#ifndef COMPILINGIF_H
#define COMPILINGIF_H

// ============================================================
//  TFT — единая точка настроек
// ============================================================
//
//  ВАЖНО: По умолчанию включен минимальный набор (для AVR).
//  Чтобы использовать библиотеку на полную катушку (ESP32/STM32),
//  раскомментируйте нужные блоки, установив значения в 1.
//
// ============================================================


// ------------------------------------------------------------
//  1. ЯЗЫК И ШРИФТЫ
// ------------------------------------------------------------

// Русский шрифт в прошивке (1 = включить, 0 = вырезать нафиг)
// Занимает ~2-3 КБ Flash. Выключено по умолчанию.
#ifndef TFT_USE_RUSSIAN
#define TFT_USE_RUSSIAN        0
#endif

// Спецсимволы (валюты, математика: ±, √, ∞, ₽, €).
// Занимает немного Flash. Выключено по умолчанию.
#ifndef TFT_USE_SPECIAL_GLYPHS
#define TFT_USE_SPECIAL_GLYPHS 0
#endif

// Как выводить русский:
// 0 = через ID (AVR, [#1]..[#66]) — экономия Flash
// 1 = через текст (STM32/ESP32, "Привет") — UTF-8 парсер
#ifndef TFT_PRINT_RU_MODE
#define TFT_PRINT_RU_MODE      0
#endif

// UTF-8 парсер: включается автоматически, если:
//  - TFT_PRINT_RU_MODE == 1 (текстовый русский), ИЛИ
//  - платформа ESP32/STM32 (там хватает Flash)
#ifndef TFT_UTF8_SUPPORT
    #if TFT_PRINT_RU_MODE == 1
        #define TFT_UTF8_SUPPORT 1
    #elif defined(ESP32) || defined(ARDUINO_ARCH_STM32) || defined(STM32F4) || defined(USE_HAL_DRIVER)
        #define TFT_UTF8_SUPPORT 1
    #else
        #define TFT_UTF8_SUPPORT 0
    #endif
#endif


// ------------------------------------------------------------
//  2. PRINTF (Управляющие спецификаторы)
// ------------------------------------------------------------
//  По умолчанию включен только базовый набор для чисел и строк.
//  Float, hex, bin, ptr и точность выключены (сильно экономят Flash).

// Поддержка %u (unsigned int)
#ifndef TFT_PRINTF_UINT
#define TFT_PRINTF_UINT        1
#endif

// Поддержка %x, %X (hex)
#ifndef TFT_PRINTF_HEX
#define TFT_PRINTF_HEX         0
#endif

// Поддержка %o (octal)
#ifndef TFT_PRINTF_OCT
#define TFT_PRINTF_OCT         0
#endif

// Поддержка %b (binary)
#ifndef TFT_PRINTF_BIN
#define TFT_PRINTF_BIN         0
#endif

// Поддержка %f, %F, %e, %E (float). Требует libm (на AVR жрет 2-3 КБ).
#ifndef TFT_PRINTF_FLOAT
#define TFT_PRINTF_FLOAT       0
#endif

// Поддержка %c (char)
#ifndef TFT_PRINTF_CHAR
#define TFT_PRINTF_CHAR        1
#endif

// Поддержка %s (string)
#ifndef TFT_PRINTF_STRING
#define TFT_PRINTF_STRING      1
#endif

// Поддержка %p (pointer)
#ifndef TFT_PRINTF_PTR
#define TFT_PRINTF_PTR         0
#endif

// Поддержка точности (%.2f, %.3s). Выключено по умолчанию.
#ifndef TFT_PRINTF_PRECISION
#define TFT_PRINTF_PRECISION   0
#endif

// Дополнительные режимы DrawPrintf
// 0 = только базовый DrawPrintf (быстро, AVR)
#ifndef TFT_USE_DRAWPRINTF
#define TFT_USE_DRAWPRINTF     1
#endif

// 1 = Поддержка вертикального текста (нестабильно, может не работать потому что я мало уделил этому внимание)
#ifndef TFT_USE_VERTICAL_TEXT
#define TFT_USE_VERTICAL_TEXT  0
#endif


// ------------------------------------------------------------
//  3. ФИГУРЫ (Базовые включены, тяжелые выключены)
// ------------------------------------------------------------

// Базовые линии (нужны почти всегда)
#ifndef TFT_FIGURE_LINE
#define TFT_FIGURE_LINE        1
#endif

// Прямоугольники (FillRect, LineRect)
#ifndef TFT_FIGURE_RECT
#define TFT_FIGURE_RECT        1
#endif

// Круги (базовые, без поворота: DrawCircle, FillCircle)
#ifndef TFT_FIGURE_CIRCLE
#define TFT_FIGURE_CIRCLE      1
#endif

// Треугольники (базовые, без поворота)
#ifndef TFT_FIGURE_TRIANGLE
#define TFT_FIGURE_TRIANGLE    0
#endif

// --- ПРОДВИНУТЫЕ ФИГУРЫ С ПОВОРОТОМ И СКРУГЛЕНИЕМ (Тяжелые) ---

// Поворот прямоугольников (требует sinf/cosf)
#ifndef TFT_USE_RECT_ROTATION
#define TFT_USE_RECT_ROTATION  0
#endif

// Поворот овалов (FillOval, LineOval с углом)
#ifndef TFT_USE_OVAL_ROTATION
#define TFT_USE_OVAL_ROTATION  0
#endif

// Поворот треугольников
#ifndef TFT_USE_TRIANGLE_ROTATION
#define TFT_USE_TRIANGLE_ROTATION 0
#endif


// ------------------------------------------------------------
//  4. СПРАЙТЫ И БУФЕРИЗАЦИЯ (Выключено по умолчанию)
// ------------------------------------------------------------

// LiteSprite — статический буфер в RAM.
// Если выключено, все функции рисуют напрямую в экран.
#ifndef TFT_USE_LITE_SPRITE
#define TFT_USE_LITE_SPRITE    0
#endif

// Поддержка PushBuffer и низкоуровневой записи в буфер.
// Включать только если используете TFT_USE_LITE_SPRITE.
#ifndef PUSH_BUFFER
#define PUSH_BUFFER            0
#endif

// Патч-буфер (восстановление фона под текстом/спрайтом).
// Зависит от TFT_USE_DRAWPRINTF_ADVANCED.
#ifndef TFT_USE_PATCH
#define TFT_USE_PATCH          0
#endif

// Расширенный DrawPrintf с прозрачным фоном и патч-буфером.
// ТРЕБУЕТ TFT_USE_PATCH=1 и PUSH_BUFFER=1 (для буферизации).
#ifndef TFT_USE_DRAWPRINTF_ADVANCED
#define TFT_USE_DRAWPRINTF_ADVANCED 0
#endif


// ------------------------------------------------------------
//  5. ДИСПЛЕЙ И ИНИЦИАЛИЗАЦИЯ
// ------------------------------------------------------------

// Режим инициализации:
// 0 = блокирующий (простой, для AVR)
// 1 = неблокирующий по таймеру (для ESP/STM32)
// 2 = ручной (вызов шагов)
#ifndef TFT_INIT_MODE
#define TFT_INIT_MODE          0
#endif

// BGR-бит в MADCTL: 0x08 для BGR-панелей (ST7735), 0x00 для RGB.
// если цвета не правельные можно менять макрос 0x00 или 0x08
#ifndef TFT_MADCTL_BGR
#define TFT_MADCTL_BGR         0x08
#endif

// Максимальная ширина глифа (для cols[] на стеке)
#ifndef TFT_MAX_GLYPH_W
#define TFT_MAX_GLYPH_W        6
#endif

// Маркер прозрачности для DrawPrintf
#ifndef TRANSPARENT
#define TRANSPARENT            0xFFFFFFFF
#endif


// ============================================================
//  ПРОВЕРКИ СОВМЕСТИМОСТИ (Ошибки компиляции)
// ============================================================

#if TFT_USE_DRAWPRINTF_ADVANCED && !TFT_USE_PATCH
    #error "TFT_USE_DRAWPRINTF_ADVANCED требует TFT_USE_PATCH=1"
#endif

#if TFT_USE_DRAWPRINTF_ADVANCED && !PUSH_BUFFER
    #error "TFT_USE_DRAWPRINTF_ADVANCED требует PUSH_BUFFER=1 (нужен буфер для патча)"
#endif

#if TFT_UTF8_SUPPORT && !TFT_USE_RUSSIAN && TFT_PRINT_RU_MODE == 1
    #error "TFT_PRINT_RU_MODE=1 требует TFT_USE_RUSSIAN=1"
#endif

#endif // COMPILINGIF_H