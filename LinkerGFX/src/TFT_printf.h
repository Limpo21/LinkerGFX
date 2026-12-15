// ============================================================
//  LinkerGFX — <TFT_Printf.h>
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

#if defined(TFT_PLATFORM_ARDUINO) || defined(TFT_PLATFORM_AVR) || defined(TFT_PLATFORM_ESP32)
    #include <Arduino.h>
#endif

// ============================================================
//  TFT_Printf — текст, UTF-8, printf-подобный вывод
// ============================================================
//
//  Универсальность:
//   - getGlyph<Provider>(c, w) — можно подменить таблицу шрифтов
//   - TFT_GetGlyphByIDT<Mapper>(id) — кастомный маппер ID -> глиф
//   - utf8ToUnicode<Policy>(str) — можно подменить UTF-8 парсер
//   - drawString<Provider>, drawNumber*<Provider> — шаблонные
//
//  По умолчанию всё работает как раньше (через getGlyph / utf8ToUnicode
//  / TFT_GetGlyphByID). Шаблонные параметры имеют дефолты.
// ============================================================

// ============================================================
//  getGlyph — ASCII + спецсимволы (базовая реализация)
//  Шаблонный параметр Provider позволяет подменить таблицу шрифтов.
//  По умолчанию — встроенная (format_font*, en_font*).
// ============================================================
template<typename Driver>
const uint8_t* TFT_Base<Driver>::getGlyph(char c, uint8_t& w) {
    if (c >= '0' && c <= '9') { w = 5; return format_font5x7[2 + (c - '0')]; }
    if (c == ' ') { w = 4; return format_font4x7[0]; }

    if (c >= 'A' && c <= 'Z') {
        switch(c) {
            case 'A': w=5; return en_font5x7[17];
            case 'B': w=4; return en_font4x7[10];
            case 'C': w=5; return en_font5x7[18];
            case 'D': w=5; return en_font5x7[19];
            case 'E': w=3; return format_font3x7[17];
            case 'F': w=3; return en_font3x7[5];
            case 'G': w=5; return en_font5x7[20];
            case 'H': w=4; return en_font4x7[11];
            case 'I': w=3; return en_font3x7[6];
            case 'J': w=4; return en_font4x7[12];
            case 'K': w=4; return en_font4x7[13];
            case 'L': w=3; return format_font3x7[18];
            case 'M': w=5; return en_font5x7[21];
            case 'N': w=5; return en_font5x7[22];
            case 'O': w=5; return en_font5x7[23];
            case 'P': w=4; return en_font4x7[14];
            case 'Q': w=5; return en_font5x7[24];
            case 'R': w=4; return en_font4x7[15];
            case 'S': w=4; return en_font4x7[16];
            case 'T': w=5; return en_font5x7[25];
            case 'U': w=5; return en_font5x7[26];
            case 'V': w=5; return en_font5x7[27];
            case 'W': w=5; return en_font5x7[28];
            case 'X': w=5; return format_font5x7[20];
            case 'Y': w=5; return en_font5x7[29];
            case 'Z': w=5; return en_font5x7[30];
        }
    }

    if (c >= 'a' && c <= 'z') {
        switch(c) {
            case 'a': w=4; return en_font4x7[2];
            case 'b': w=4; return en_font4x7[3];
            case 'c': w=4; return format_font4x7[6];
            case 'd': w=4; return format_font4x7[7];
            case 'e': w=4; return format_font4x7[8];
            case 'f': w=4; return format_font4x7[10];
            case 'g': w=4; return en_font4x7[4];
            case 'h': w=5; return format_font5x7[18];
            case 'i': w=3; return format_font3x7[15];
            case 'j': w=3; return en_font3x7[4];
            case 'k': w=4; return en_font4x7[5];
            case 'l': w=3; return format_font3x7[16];
            case 'm': w=5; return en_font5x7[13];
            case 'n': w=5; return format_font5x7[19];
            case 'o': w=4; return format_font4x7[9];
            case 'p': w=4; return format_font4x7[11];
            case 'q': w=4; return en_font4x7[6];
            case 'r': w=5; return en_font5x7[14];
            case 's': w=5; return format_font5x7[16];
            case 't': w=4; return en_font4x7[7];
            case 'u': w=4; return format_font4x7[12];
            case 'v': w=5; return en_font5x7[15];
            case 'w': w=5; return en_font5x7[16];
            case 'x': w=5; return format_font5x7[17];
            case 'y': w=4; return en_font4x7[8];
            case 'z': w=4; return en_font4x7[9];
        }
    }

    switch(c) {
        case '(': w=3; return format_font3x7[0];
        case ')': w=3; return format_font3x7[1];
        case ',': w=3; return format_font3x7[2];
        case '/': w=3; return format_font3x7[3];
        case '!': w=3; return format_font3x7[4];
        case '.': w=3; return format_font3x7[5];
        case ':': w=3; return format_font3x7[6];
        case '`': w=3; return format_font3x7[7];
        case '|': w=3; return format_font3x7[8];
        case '<': w=3; return format_font3x7[9];
        case '>': w=3; return format_font3x7[10];
        case '[': w=3; return format_font3x7[11];
        case ']': w=3; return format_font3x7[12];
        case '^': w=3; return format_font3x7[13];
        case '\\': w=3; return format_font3x7[14];
        case '-': w=4; return format_font4x7[1];
        case '=': w=4; return format_font4x7[2];
        case '?': w=4; return format_font4x7[3];
        case '{': w=4; return format_font4x7[4];
        case '}': w=4; return format_font4x7[5];
        case '+': w=5; return format_font5x7[0];
        case '%': w=5; return format_font5x7[1];
        case '#': w=5; return format_font5x7[12];
        case '$': w=5; return format_font5x7[13];
        case '_': w=5; return format_font5x7[14];
        case '&': w=5; return format_font5x7[15];
        case '*': w=5; return format_font5x7[21];
        case '@': w=6; return format_font6x7[0];
        case '~': w=6; return format_font6x7[1];
        case '\'': w=3; return en_font3x7[1];
        case '"': w=3; return en_font3x7[2];
        case ';': w=3; return en_font3x7[3];
    }

#if TFT_USE_RUSSIAN && (TFT_PRINT_RU_MODE == 1)
    if ((uint8_t)c >= 0x80) { w = 4; return format_font4x7[0]; }
#endif

    // Fallback: '?' — индикатор «неизвестный символ», а не пробел.
    w = 4;
    return format_font4x7[3];   // '?'
}

// ============================================================
//  TFT_GetGlyphByID — три switch по группам (базовая реализация)
//  1..33   : строчные русские
//  34..66  : заглавные русские
//  67..86  : спецсимволы
// ============================================================

#ifndef TFT_USE_SPECIAL_GLYPHS
#define TFT_USE_SPECIAL_GLYPHS 1
#endif

inline TFTGlyphRef TFT_GetGlyphByID(uint8_t id) {

#if TFT_USE_RUSSIAN
    if (id >= 1 && id <= 33) {
        switch (id) {
            case  1: return { ru_font4x7[0],  4 }; // а
            case  2: return { ru_font4x7[1],  4 }; // б
            case  3: return { ru_font4x7[2],  4 }; // в
            case  4: return { ru_font3x7[0],  3 }; // г
            case  5: return { ru_font5x7[0],  5 }; // д
            case  6: return { ru_font3x7[1],  3 }; // е
            case  7: return { ru_font3x7[2],  3 }; // ё
            case  8: return { ru_font5x7[1],  5 }; // ж
            case  9: return { ru_font3x7[3],  3 }; // з
            case 10: return { ru_font4x7[3],  4 }; // и
            case 11: return { ru_font4x7[15], 4 }; // й
            case 12: return { ru_font4x7[4],  4 }; // к
            case 13: return { ru_font5x7[2],  5 }; // л
            case 14: return { ru_font5x7[3],  5 }; // м
            case 15: return { ru_font4x7[5],  4 }; // н
            case 16: return { ru_font4x7[6],  4 }; // о
            case 17: return { ru_font4x7[7],  4 }; // п
            case 18: return { ru_font4x7[8],  4 }; // р
            case 19: return { ru_font4x7[9],  4 }; // с
            case 20: return { ru_font3x7[4],  3 }; // т
            case 21: return { ru_font4x7[10], 4 }; // у
            case 22: return { ru_font5x7[4],  5 }; // ф
            case 23: return { ru_font5x7[5],  5 }; // х
            case 24: return { ru_font5x7[6],  5 }; // ц
            case 25: return { ru_font4x7[11], 4 }; // ч
            case 26: return { ru_font5x7[7],  5 }; // ш
            case 27: return { ru_font6x7[0],  6 }; // щ
            case 28: return { ru_font5x7[8],  5 }; // ъ
            case 29: return { ru_font5x7[24], 5 }; // ы
            case 30: return { ru_font4x7[12], 4 }; // ь
            case 31: return { ru_font4x7[13], 4 }; // э
            case 32: return { ru_font5x7[9],  5 }; // ю
            case 33: return { ru_font4x7[14], 4 }; // я
            default: break;
        }
    }

    if (id >= 34 && id <= 66) {
        switch (id) {
            case 34: return { ru_font5x7[10], 5 }; // А
            case 35: return { ru_font4x7[16], 4 }; // Б
            case 36: return { ru_font4x7[17], 4 }; // В
            case 37: return { ru_font4x7[18], 4 }; // Г
            case 38: return { ru_font6x7[1],  6 }; // Д
            case 39: return { ru_font4x7[19], 4 }; // Е
            case 40: return { ru_font4x7[19], 4 }; // Ё (= Е, глифа нет)
            case 41: return { ru_font5x7[11], 5 }; // Ж
            case 42: return { ru_font4x7[20], 4 }; // З
            case 43: return { ru_font5x7[12], 5 }; // И
            case 44: return { ru_font5x7[12], 5 }; // Й (= И, глифа нет)
            case 45: return { ru_font4x7[21], 4 }; // К
            case 46: return { ru_font5x7[13], 5 }; // Л
            case 47: return { ru_font5x7[14], 5 }; // М
            case 48: return { ru_font4x7[22], 4 }; // Н
            case 49: return { ru_font5x7[15], 5 }; // О
            case 50: return { ru_font5x7[16], 5 }; // П
            case 51: return { ru_font4x7[23], 4 }; // Р
            case 52: return { ru_font5x7[17], 5 }; // С
            case 53: return { ru_font5x7[18], 5 }; // Т
            case 54: return { ru_font4x7[24], 4 }; // У
            case 55: return { ru_font5x7[19], 5 }; // Ф
            case 56: return { ru_font5x7[20], 5 }; // Х
            case 57: return { ru_font6x7[2],  6 }; // Ц
            case 58: return { ru_font5x7[21], 5 }; // Ч
            case 59: return { ru_font5x7[22], 5 }; // Ш
            case 60: return { ru_font6x7[3],  6 }; // Щ
            case 61: return { ru_font5x7[23], 5 }; // Ъ
            case 62: return { ru_font6x7[4],  6 }; // Ы
            case 63: return { ru_font4x7[25], 4 }; // Ь
            case 64: return { ru_font5x7[25], 5 }; // Э
            case 65: return { ru_font6x7[5],  6 }; // Ю
            case 66: return { ru_font4x7[26], 4 }; // Я
            default: break;
        }
    }
#endif // TFT_USE_RUSSIAN

#if TFT_USE_SPECIAL_GLYPHS
    if (id >= 67 && id <= 86) {
        switch (id) {
            case 67: return { en_font5x7[5],  5 }; // —
            case 68: return { en_font5x7[6],  5 }; // •
            case 69: return { en_font5x7[7],  5 }; // цент
            case 70: return { en_font5x7[8],  5 }; // юань
            case 71: return { en_font5x7[9],  5 }; // €
            case 72: return { en_font5x7[10], 5 }; // ₽
            case 73: return { en_font5x7[11], 5 }; // гривна
            case 74: return { en_font5x7[12], 5 }; // тенге
            case 75: return { en_font5x7[0],  5 }; // ±
            case 76: return { en_font5x7[1],  5 }; // ≠
            case 77: return { en_font5x7[2],  5 }; // √
            case 78: return { en_font5x7[3],  5 }; // ∞
            case 79: return { en_font5x7[4],  5 }; // π
            case 80: return { en_font3x7[0],  3 }; // °
            case 81: return { en_font3x7[1],  3 }; // '
            case 82: return { en_font3x7[2],  3 }; // "
            case 83: return { en_font3x7[3],  3 }; // ;
            case 84: return { en_font6x7[0],  6 }; // ≈
            default: break;
        }
    }
#endif

    return { nullptr, 0 };
}

// ============================================================
//  TFT_GetGlyphByIDT<Mapper> — шаблонная обёртка для кастомных
//  мапперов. По умолчанию Mapper = TFTDefaultGlyphMapper, который
//  просто вызывает TFT_GetGlyphByID. Пользователь может подставить
//  свой Mapper (например, другой набор глифов/ID).
// ============================================================
struct TFTDefaultGlyphMapper {
    static TFTGlyphRef map(uint8_t id) { return TFT_GetGlyphByID(id); }
};

template<typename Mapper>
inline TFTGlyphRef TFT_GetGlyphByIDT(uint8_t id) {
    return Mapper::map(id);
}

// ============================================================
//  UTF-8 → Unicode (2/3/4 байта, с валидацией continuation)
//  Шаблонный параметр Policy позволяет подменить поведение
//  (например, для 4-байтных последовательностей). По умолчанию —
//  TFTDefaultUtf8Policy (текущее поведение).
// ============================================================
#if TFT_UTF8_SUPPORT
template<typename Driver>
uint16_t TFT_Base<Driver>::utf8ToUnicode(const char*& str) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(str);
    uint8_t b1 = s[0];
    if (b1 < 0x80) { str += 1; return b1; }

    if ((b1 & 0xE0) == 0xC0) {                 // 2 байта
        uint8_t b2 = s[1];
        if ((b2 & 0xC0) != 0x80) { str += 1; return '?'; }
        str += 2;
        return ((uint16_t)(b1 & 0x1F) << 6) | (b2 & 0x3F);
    }

    if ((b1 & 0xF0) == 0xE0) {                 // 3 байта
        uint8_t b2 = s[1], b3 = s[2];
        if ((b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) { str += 1; return '?'; }
        str += 3;
        return ((uint16_t)(b1 & 0x0F) << 12) |
               ((uint16_t)(b2 & 0x3F) << 6)  |
                (uint16_t)(b3 & 0x3F);
    }

    if ((b1 & 0xF8) == 0xF0) {                 // 4 байта (вне BMP)
        str += 4;
        return '?';
    }

    str += 1;
    return '?';
}

// Политика по умолчанию: «всё как раньше».
struct TFTDefaultUtf8Policy {
    // Возвращает длину последовательности по первому байту.
    static uint8_t seqLen(uint8_t b1) {
        if (b1 < 0x80) return 1;
        if ((b1 & 0xE0) == 0xC0) return 2;
        if ((b1 & 0xF0) == 0xE0) return 3;
        if ((b1 & 0xF8) == 0xF0) return 4;
        return 1;
    }
    // 4-байтные последовательности: по умолчанию '?'
    static uint16_t onFourByte(uint16_t /*unused*/) { return '?'; }
};

// Шаблонный парсер с политикой. По умолчанию = текущее поведение.
template<typename Policy>
inline uint16_t TFT_Utf8ToUnicodePolicy(const char*& str) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(str);
    uint8_t b1 = s[0];
    uint8_t len = Policy::seqLen(b1);
    if (len == 1) { str += 1; return b1; }
    if (len == 2) {
        uint8_t b2 = s[1];
        if ((b2 & 0xC0) != 0x80) { str += 1; return '?'; }
        str += 2;
        return ((uint16_t)(b1 & 0x1F) << 6) | (b2 & 0x3F);
    }
    if (len == 3) {
        uint8_t b2 = s[1], b3 = s[2];
        if ((b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) { str += 1; return '?'; }
        str += 3;
        return ((uint16_t)(b1 & 0x0F) << 12) |
               ((uint16_t)(b2 & 0x3F) << 6)  |
                (uint16_t)(b3 & 0x3F);
    }
    // 4 байта — политика решает
    str += 4;
    return Policy::onFourByte(0);
}
#endif

#if TFT_UTF8_SUPPORT

// fallback для платформ без avr/pgmspace.h (STM32 CubeIDE и т.п.)
#if !defined(pgm_read_word) && !defined(TFT_PLATFORM_AVR)
    #include <string.h>
    #ifndef memcpy_P
        #define memcpy_P memcpy
    #endif
#endif

struct TFTUniMap { uint16_t uni; const uint8_t* bmp; uint8_t w; };

// Строго по возрастанию uni (для бинарного поиска).
static const TFTUniMap tftUniMap[] PROGMEM = {

#if TFT_USE_SPECIAL_GLYPHS
    // спецсимволы (0x00B0..0x03C0)
    { 0x00B0, en_font3x7[0],  3 }, // °
    { 0x00B1, en_font5x7[0],  5 }, // ±
    { 0x00B7, en_font5x7[6],  5 }, // •
    { 0x00D7, en_font5x7[1],  5 }, // ×  (в шрифте ≠, отдельного × нет)
    { 0x03C0, en_font5x7[4],  5 }, // π
#endif

#if TFT_USE_RUSSIAN
    // кириллица (0x0401, 0x0410..0x042F, 0x0430..0x044F, 0x0451)
    { 0x0401, ru_font4x7[19], 4 }, // Ё (= Е)
    { 0x0410, ru_font5x7[10], 5 }, // А
    { 0x0411, ru_font4x7[16], 4 }, // Б
    { 0x0412, ru_font4x7[17], 4 }, // В
    { 0x0413, ru_font4x7[18], 4 }, // Г
    { 0x0414, ru_font6x7[1],  6 }, // Д
    { 0x0415, ru_font4x7[19], 4 }, // Е
    { 0x0416, ru_font5x7[11], 5 }, // Ж
    { 0x0417, ru_font4x7[20], 4 }, // З
    { 0x0418, ru_font5x7[12], 5 }, // И
    { 0x0419, ru_font5x7[12], 5 }, // Й (= И)
    { 0x041A, ru_font4x7[21], 4 }, // К
    { 0x041B, ru_font5x7[13], 5 }, // Л
    { 0x041C, ru_font5x7[14], 5 }, // М
    { 0x041D, ru_font4x7[22], 4 }, // Н
    { 0x041E, ru_font5x7[15], 5 }, // О
    { 0x041F, ru_font5x7[16], 5 }, // П
    { 0x0420, ru_font4x7[23], 4 }, // Р
    { 0x0421, ru_font5x7[17], 5 }, // С
    { 0x0422, ru_font5x7[18], 5 }, // Т
    { 0x0423, ru_font4x7[24], 4 }, // У
    { 0x0424, ru_font5x7[19], 5 }, // Ф
    { 0x0425, ru_font5x7[20], 5 }, // Х
    { 0x0426, ru_font6x7[2],  6 }, // Ц
    { 0x0427, ru_font5x7[21], 5 }, // Ч
    { 0x0428, ru_font5x7[22], 5 }, // Ш
    { 0x0429, ru_font6x7[3],  6 }, // Щ
    { 0x042A, ru_font5x7[23], 5 }, // Ъ
    { 0x042B, ru_font6x7[4],  6 }, // Ы
    { 0x042C, ru_font4x7[25], 4 }, // Ь
    { 0x042D, ru_font5x7[25], 5 }, // Э
    { 0x042E, ru_font6x7[5],  6 }, // Ю
    { 0x042F, ru_font4x7[26], 4 }, // Я

    { 0x0430, ru_font4x7[0],  4 }, // а
    { 0x0431, ru_font4x7[1],  4 }, // б
    { 0x0432, ru_font4x7[2],  4 }, // в
    { 0x0433, ru_font3x7[0],  3 }, // г
    { 0x0434, ru_font5x7[0],  5 }, // д
    { 0x0435, ru_font3x7[1],  3 }, // е
    { 0x0436, ru_font5x7[1],  5 }, // ж
    { 0x0437, ru_font3x7[3],  3 }, // з
    { 0x0438, ru_font4x7[3],  4 }, // и
    { 0x0439, ru_font4x7[15], 4 }, // й
    { 0x043A, ru_font4x7[4],  4 }, // к
    { 0x043B, ru_font5x7[2],  5 }, // л
    { 0x043C, ru_font5x7[3],  5 }, // м
    { 0x043D, ru_font4x7[5],  4 }, // н
    { 0x043E, ru_font4x7[6],  4 }, // о
    { 0x043F, ru_font4x7[7],  4 }, // п
    { 0x0440, ru_font4x7[8],  4 }, // р
    { 0x0441, ru_font4x7[9],  4 }, // с
    { 0x0442, ru_font3x7[4],  3 }, // т
    { 0x0443, ru_font4x7[10], 4 }, // у
    { 0x0444, ru_font5x7[4],  5 }, // ф
    { 0x0445, ru_font5x7[5],  5 }, // х
    { 0x0446, ru_font5x7[6],  5 }, // ц
    { 0x0447, ru_font4x7[11], 4 }, // ч
    { 0x0448, ru_font5x7[7],  5 }, // ш
    { 0x0449, ru_font6x7[0],  6 }, // щ
    { 0x044A, ru_font5x7[8],  5 }, // ъ
    { 0x044B, ru_font5x7[24], 5 }, // ы
    { 0x044C, ru_font4x7[12], 4 }, // ь
    { 0x044D, ru_font4x7[13], 4 }, // э
    { 0x044E, ru_font5x7[9],  5 }, // ю
    { 0x044F, ru_font4x7[14], 4 }, // я
    { 0x0451, ru_font3x7[2],  3 }, // ё
#endif

#if TFT_USE_SPECIAL_GLYPHS
    // типографика/математика (0x2014..0x221E)
    { 0x2014, en_font5x7[5],  5 }, // —
    { 0x2026, en_font5x7[6],  5 }, // …  (в шрифте •)
    { 0x20AC, en_font5x7[9],  5 }, // €
    { 0x2116, en_font5x7[10], 5 }, // №  (в шрифте ₽)
    { 0x221A, en_font5x7[2],  5 }, // √
    { 0x221E, en_font5x7[3],  5 }, // ∞
#endif
};

static const uint8_t tftUniMapSize =
    sizeof(tftUniMap) / sizeof(tftUniMap[0]);

template<typename Driver>
const uint8_t* TFT_Base<Driver>::getGlyphUnicode(uint16_t uni, uint8_t& w) {
    if (uni < 0x80) return getGlyph((char)uni, w);

    int16_t lo = 0;
    int16_t hi = (int16_t)tftUniMapSize - 1;
    while (lo <= hi) {
        int16_t mid = (lo + hi) >> 1;
        TFTUniMap e;
        memcpy_P(&e, &tftUniMap[mid], sizeof(e));

        if (e.uni == uni) { w = e.w; return e.bmp; }
        if (e.uni <  uni) lo = mid + 1;
        else              hi = mid - 1;
    }

    return getGlyph('?', w);
}
#endif // TFT_UTF8_SUPPORT

// ============================================================
//  parseFormat — с запоминанием length
// ============================================================
template<typename Driver>
const char* TFT_Base<Driver>::parseFormat(const char* p, FormatSpec& spec) {
    spec.leftAlign = false;
    spec.plusSign  = false;
    spec.spaceSign = false;
    spec.zeroPad   = false;
    spec.altForm   = false;
    spec.hasPrecision = false;
    spec.width     = 0;
    spec.precision = 0;
    spec.length    = 0;
    spec.type      = '\0';

    for (;;) {
        char c = *p;
        if      (c == '-') { spec.leftAlign = true; p++; }
        else if (c == '+') { spec.plusSign  = true; p++; }
        else if (c == ' ') { spec.spaceSign = true; p++; }
        else if (c == '0') { spec.zeroPad   = true; p++; }
        else if (c == '#') { spec.altForm   = true; p++; }
        else break;
    }

    while (*p >= '0' && *p <= '9') { spec.width = spec.width * 10 + (*p - '0'); p++; }

#if TFT_PRINTF_PRECISION
    if (*p == '.') {
        spec.hasPrecision = true;
        p++;
        while (*p >= '0' && *p <= '9') { spec.precision = spec.precision * 10 + (*p - '0'); p++; }
    }
#else
    if (*p == '.') { p++; while (*p >= '0' && *p <= '9') p++; }
#endif

    // length modifiers
    if (*p == 'h') {
        p++;
        if (*p == 'h') { spec.length = 'H'; p++; }
        else           { spec.length = 'h'; }
    } else if (*p == 'l') {
        p++;
        if (*p == 'l') { spec.length = 'L'; p++; }
        else           { spec.length = 'l'; }
    } else if (*p == 'L') { spec.length = 'D'; p++; }
    else if (*p == 'z')   { spec.length = 'z'; p++; }

    spec.type = *p;
    if (*p) p++;
    return p;
}

// ============================================================
//  formatUIntToBuf — база для ВСЕХ целых
//  Принимает unsigned long + флаг negative. Без потери бит.
// ============================================================
template<typename Driver>
uint8_t TFT_Base<Driver>::formatUIntToBuf(
        char* buf, unsigned long uv, bool negative,
        const FormatSpec& spec, uint8_t base, bool upper)
{
    const char* digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    char digitsRev[32];
    uint8_t nd = 0;

    if (uv == 0) { digitsRev[nd++] = '0'; }
    else { while (uv > 0) { digitsRev[nd++] = digits[uv % base]; uv /= base; } }

    char prefix[3];
    uint8_t np = 0;
    if (spec.altForm) {
        if      (base == 16) { prefix[np++] = '0'; prefix[np++] = upper ? 'X' : 'x'; }
        else if (base == 8)  { prefix[np++] = '0'; }
        else if (base == 2)  { prefix[np++] = '0'; prefix[np++] = 'b'; }
    }

    char sign = 0;
    if (negative)            sign = '-';
    else if (spec.plusSign)  sign = '+';
    else if (spec.spaceSign) sign = ' ';

    uint8_t total = nd + np + (sign ? 1 : 0);
    uint8_t pad   = (spec.width > total) ? (spec.width - total) : 0;
    uint8_t pos   = 0;

    if (spec.leftAlign) {
        if (sign) buf[pos++] = sign;
        for (uint8_t i = 0; i < np; i++) buf[pos++] = prefix[i];
        for (int8_t i = nd - 1; i >= 0; i--) buf[pos++] = digitsRev[i];
        for (uint8_t i = 0; i < pad; i++) buf[pos++] = ' ';
    } else if (spec.zeroPad) {
        if (sign) buf[pos++] = sign;
        for (uint8_t i = 0; i < np; i++) buf[pos++] = prefix[i];
        for (uint8_t i = 0; i < pad; i++) buf[pos++] = '0';
        for (int8_t i = nd - 1; i >= 0; i--) buf[pos++] = digitsRev[i];
    } else {
        for (uint8_t i = 0; i < pad; i++) buf[pos++] = ' ';
        if (sign) buf[pos++] = sign;
        for (uint8_t i = 0; i < np; i++) buf[pos++] = prefix[i];
        for (int8_t i = nd - 1; i >= 0; i--) buf[pos++] = digitsRev[i];
    }
    return pos;
}

// ============================================================
//  formatIntToBuf — обёртка, без UB при LONG_MIN
// ============================================================
template<typename Driver>
uint8_t TFT_Base<Driver>::formatIntToBuf(
        char* buf, long value, const FormatSpec& spec, uint8_t base, bool upper)
{
    bool negative = false;
    unsigned long uv;
    if (base == 10 && value < 0) {
        negative = true;
        uv = (unsigned long)(-(value + 1)) + 1;
    } else {
        uv = (unsigned long)value;
    }
    return formatUIntToBuf(buf, uv, negative, spec, base, upper);
}
// ============================================================
//  drawString — вывод строки с учетом точности
// ============================================================
#if TFT_PRINTF_STRING
template<typename Display>
void TFT_Base<Display>::drawString(int16_t& x, int16_t& y, int size,
                                   const char* s, const FormatSpec& spec)
{
    if (!s) s = "(null)";

    uint8_t len = 0;
    if (spec.hasPrecision) {
        while (s[len] && len < 255 && len < spec.precision) len++;
    } else {
        while (s[len] && len < 255) len++;
    }

    // Пиксельная ширина по фактическим глифам
    uint16_t pixelW = 0;
    for (uint8_t i = 0; i < len; i++) {
        uint8_t w = 0;
        getGlyph(s[i], w);
        pixelW += (w + 1) * size;
    }
    if (pixelW > 0) pixelW -= size;

    // Целевая ширина для выравнивания (spec.width * 5 * size)
    uint32_t targetW = (uint32_t)spec.width * 5u * (uint32_t)size;
    uint32_t padPx   = (!spec.leftAlign && targetW > pixelW) ? (targetW - pixelW) : 0;
    x += (int16_t)padPx;

    for (uint8_t i = 0; i < len; i++) {
        uint8_t w = 0;
        const uint8_t* bmp = getGlyph(s[i], w);
        drawGlyph(x, y, bmp, w, size); // <-- Единый вызов drawGlyph
        advanceCursor(x, y, size, w);
    }
    
    if (spec.leftAlign && targetW > pixelW) x += (int16_t)(targetW - pixelW);
}
#endif
// ============================================================
//  drawNumberInt — через formatIntToBuf
// ============================================================
template<typename Driver>
void TFT_Base<Driver>::drawNumberInt(int16_t& x, int16_t& y, int size,
                                      long value, const FormatSpec& spec)
{
    char buf[40];
    uint8_t len = formatIntToBuf(buf, value, spec, 10, false);
    for (uint8_t i = 0; i < len; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}

// ============================================================
//  drawNumberUInt/Hex/Oct/Bin — через formatUIntToBuf
//  БЕЗ (long)value — старшие биты сохраняются
// ============================================================
#if TFT_PRINTF_UINT
template<typename Driver>
void TFT_Base<Driver>::drawNumberUInt(int16_t& x, int16_t& y, int size,
                                       unsigned long value, const FormatSpec& spec)
{
    char buf[40];
    uint8_t len = formatUIntToBuf(buf, value, false, spec, 10, false);
    for (uint8_t i = 0; i < len; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}
#endif

#if TFT_PRINTF_HEX
template<typename Driver>
void TFT_Base<Driver>::drawNumberHex(int16_t& x, int16_t& y, int size,
                                      unsigned long value, const FormatSpec& spec, bool upper)
{
    char buf[40];
    uint8_t len = formatUIntToBuf(buf, value, false, spec, 16, upper);
    for (uint8_t i = 0; i < len; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}
#endif

#if TFT_PRINTF_OCT
template<typename Driver>
void TFT_Base<Driver>::drawNumberOct(int16_t& x, int16_t& y, int size,
                                      unsigned long value, const FormatSpec& spec)
{
    char buf[40];
    uint8_t len = formatUIntToBuf(buf, value, false, spec, 8, false);
for (uint8_t i = 0; i < len; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}
#endif

#if TFT_PRINTF_BIN
template<typename Driver>
void TFT_Base<Driver>::drawNumberBin(int16_t& x, int16_t& y, int size,
                                      unsigned long value, const FormatSpec& spec)
{
    char buf[40];
    uint8_t len = formatUIntToBuf(buf, value, false, spec, 2, false);
    for (uint8_t i = 0; i < len; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}
#endif

// ============================================================
//  drawNumberFloat — буфер 64, prec <= 15, честный %e/%E
// ============================================================
#if TFT_PRINTF_FLOAT
template<typename Display>
void TFT_Base<Display>::drawNumberFloat(int16_t& x, int16_t& y, int size,
                                        double value, const FormatSpec& spec)
{
    char buf[64];
    uint8_t pos = 0;

        bool neg = (value < 0);
    if (neg) value = -value;

    // Ограничение: unsigned long на МК — 32 бита (max ~4.29e9).
    // Если value больше, (unsigned long)(value * factor) даст UB.
    // Отсекаем: выводим "inf" (или "1e99") и выходим.
    if (value > 1.0e9) {
        const char* inf = "inf";
        for (int i = 0; inf[i]; i++) {
            uint8_t w = 0;
            const uint8_t* bmp = getGlyph(inf[i], w);
            drawGlyph(x, y, bmp, w, size);
            advanceCursor(x, y, size, w);
        }
        return;
    }

#if TFT_PRINTF_PRECISION
    uint8_t prec = spec.hasPrecision ? spec.precision : 6;
#else
    uint8_t prec = 6;
#endif
    if (prec > 15) prec = 15;

    if (spec.type == 'e' || spec.type == 'E') {
        // --- экспоненциальная запись ---
        int16_t exp10 = 0;
        if (value != 0.0) {
            while (value >= 10.0) { value /= 10.0; exp10++; }
            while (value <  1.0)  { value *= 10.0; exp10--; }
        }

        if (neg)                 buf[pos++] = '-';
        else if (spec.plusSign)  buf[pos++] = '+';
        else if (spec.spaceSign) buf[pos++] = ' ';

        double factor = 1.0;
        for (uint8_t i = 0; i < prec; i++) factor *= 10.0;
        double rounded = value * factor + 0.5;
        unsigned long intPart  = (unsigned long)(rounded / factor);
        unsigned long fracPart = (unsigned long)rounded - intPart * (unsigned long)factor;

        char intBuf[16]; uint8_t ni = 0;
        if (intPart == 0) intBuf[ni++] = '0';
        else { while (intPart > 0) { intBuf[ni++] = '0' + (intPart % 10); intPart /= 10; } }
        for (int8_t i = ni - 1; i >= 0; i--) buf[pos++] = intBuf[i];

        if (prec > 0) {
            buf[pos++] = '.';
            char fracBuf[16];
            for (uint8_t i = 0; i < prec; i++) { fracBuf[i] = '0' + (fracPart % 10); fracPart /= 10; }
            for (int8_t i = prec - 1; i >= 0; i--) buf[pos++] = fracBuf[i];
        }
        buf[pos++] = (spec.type == 'E') ? 'E' : 'e';
        if (exp10 < 0) { buf[pos++] = '-'; exp10 = -exp10; }
        else           { buf[pos++] = '+'; }

        char expBuf[4]; uint8_t ne = 0;
        if (exp10 == 0) expBuf[ne++] = '0';
        else { while (exp10 > 0) { expBuf[ne++] = '0' + (exp10 % 10); exp10 /= 10; } }
        if (ne < 2) expBuf[ne++] = '0';
        for (int8_t i = ne - 1; i >= 0; i--) buf[pos++] = expBuf[i];
    } else {
        // --- фиксированная запись ---
        double factor = 1.0;
        for (uint8_t i = 0; i < prec; i++) factor *= 10.0;
        double rounded = value * factor + 0.5;
        unsigned long intPart  = (unsigned long)(rounded / factor);
        unsigned long fracPart = (unsigned long)rounded - intPart * (unsigned long)factor;

        char intBuf[16]; uint8_t ni = 0;
        if (intPart == 0) intBuf[ni++] = '0';
        else { while (intPart > 0) { intBuf[ni++] = '0' + (intPart % 10); intPart /= 10; } }

        if (neg)                 buf[pos++] = '-';
        else if (spec.plusSign)  buf[pos++] = '+';
        else if (spec.spaceSign) buf[pos++] = ' ';

        for (int8_t i = ni - 1; i >= 0; i--) buf[pos++] = intBuf[i];

        if (prec > 0) {
            buf[pos++] = '.';
            char fracBuf[16];
            for (uint8_t i = 0; i < prec; i++) { fracBuf[i] = '0' + (fracPart % 10); fracPart /= 10; }
            for (int8_t i = prec - 1; i >= 0; i--) buf[pos++] = fracBuf[i];
        }
    }

    // Паддинг с проверкой границ
    uint8_t pad = (spec.width > pos) ? (spec.width - pos) : 0;
    if (pad > 0 && (uint16_t)pos + pad < sizeof(buf)) {
        if (spec.leftAlign) {
            for (uint8_t i = 0; i < pad; i++) buf[pos++] = ' ';
        } else if (spec.zeroPad) {
            uint8_t signLen = (buf[0]=='-' || buf[0]=='+' || buf[0]==' ') ? 1 : 0;
            for (int8_t i = pos - 1; i >= (int8_t)signLen; i--) buf[i + pad] = buf[i];
            for (uint8_t i = 0; i < pad; i++) buf[signLen + i] = '0';
            pos += pad;
        } else {
            for (int8_t i = pos - 1; i >= 0; i--) buf[i + pad] = buf[i];
            for (uint8_t i = 0; i < pad; i++) buf[i] = ' ';
            pos += pad;
        }
    }

    for (uint8_t i = 0; i < pos; i++) {
    uint8_t w = 0;
    const uint8_t* bmp = getGlyph(buf[i], w);
    drawGlyph(x, y, bmp, w, size);
    
    advanceCursor(x, y, size, w);
}
}
#endif

// ============================================================
//  advanceCursor
// ============================================================
template<typename Display>
void TFT_Base<Display>::advanceCursor(int16_t& x, int16_t& y, int size, uint8_t glyphW) {
#if TFT_USE_VERTICAL_TEXT
    if (_verticalText) { y += 7 * size + 2; return; }
#endif
    x += (glyphW + 1) * size;
}

// ============================================================
//  drawSpec — va_arg с учётом length
// ============================================================
template<typename Driver>
void TFT_Base<Driver>::drawSpec(int16_t& x, int16_t& y, int size,
                                 const FormatSpec& spec, va_list& args) {
    switch (spec.type) {
        case 'd':
        case 'i': {
            long v;
            switch (spec.length) {
                case 'l': v = va_arg(args, long); break;
                case 'L': v = (long)va_arg(args, long long); break;
                case 'h': v = (short)va_arg(args, int); break;
                case 'H': v = (signed char)va_arg(args, int); break;
                default:  v = va_arg(args, int); break;
            }
            drawNumberInt(x, y, size, v, spec);
            break;
        }
#if TFT_PRINTF_UINT
        case 'u': {
            unsigned long v;
            switch (spec.length) {
                case 'l': v = va_arg(args, unsigned long); break;
                case 'L': v = (unsigned long)va_arg(args, unsigned long long); break;
                case 'h': v = (unsigned short)va_arg(args, unsigned int); break;
                case 'H': v = (unsigned char)va_arg(args, unsigned int); break;
                default:  v = va_arg(args, unsigned int); break;
            }
            drawNumberUInt(x, y, size, v, spec);
            break;
        }
#endif
#if TFT_PRINTF_HEX
        case 'x':
        case 'X': {
            unsigned long v;
            switch (spec.length) {
                case 'l': v = va_arg(args, unsigned long); break;
                case 'L': v = (unsigned long)va_arg(args, unsigned long long); break;
                case 'h': v = (unsigned short)va_arg(args, unsigned int); break;
                case 'H': v = (unsigned char)va_arg(args, unsigned int); break;
                default:  v = va_arg(args, unsigned int); break;
            }
            drawNumberHex(x, y, size, v, spec, spec.type == 'X');
            break;
        }
#endif
#if TFT_PRINTF_OCT
        case 'o': {
            unsigned long v;
            switch (spec.length) {
                case 'l': v = va_arg(args, unsigned long); break;
                case 'L': v = (unsigned long)va_arg(args, unsigned long long); break;
                case 'h': v = (unsigned short)va_arg(args, unsigned int); break;
                case 'H': v = (unsigned char)va_arg(args, unsigned int); break;
                default:  v = va_arg(args, unsigned int); break;
            }
            drawNumberOct(x, y, size, v, spec);
            break;
        }
#endif
#if TFT_PRINTF_BIN
        case 'b': {
            unsigned long v;
            switch (spec.length) {
                case 'l': v = va_arg(args, unsigned long); break;
                case 'L': v = (unsigned long)va_arg(args, unsigned long long); break;
                case 'h': v = (unsigned short)va_arg(args, unsigned int); break;
                case 'H': v = (unsigned char)va_arg(args, unsigned int); break;
                default:  v = va_arg(args, unsigned int); break;
            }
            drawNumberBin(x, y, size, v, spec);
            break;
        }
#endif
#if TFT_PRINTF_FLOAT
        case 'f':
        case 'F':
        case 'e':
        case 'E': {
            double v = va_arg(args, double);   // float продвигается до double
            drawNumberFloat(x, y, size, v, spec);
            break;
        }
#endif
#if TFT_PRINTF_CHAR
            case 'c': {
            int v = va_arg(args, int);
            uint8_t w = 0;
            const uint8_t* bmp = getGlyph((char)v, w);
            drawGlyph(x, y, bmp, w, size);
            
            advanceCursor(x, y, size, w);
            break;
        }
#endif
#if TFT_PRINTF_STRING
        case 's': {
            const char* v = va_arg(args, const char*);
            drawString(x, y, size, v, spec);
            break;
        }
#endif
#if TFT_PRINTF_PTR
        case 'p': {
            void* v = va_arg(args, void*);
            FormatSpec sp = spec;
            sp.altForm = true;
            sp.length  = 'l';   // на 64-битных платформах указатель = long
            drawNumberHex(x, y, size, (unsigned long)(uintptr_t)v, sp, false);
            break;
        }
#endif
        case '%': {
            uint8_t w = 0;
            const uint8_t* bmp = getGlyph('%', w);
            drawGlyph(x, y, bmp, w, size);
            
            advanceCursor(x, y, size, w);
            break;
        }
        default: {
            // '%' + неизвестный спецификатор — как есть
            uint8_t w = 0;
            const uint8_t* bmpPct = getGlyph('%', w);
            drawGlyph(x, y, bmpPct, w, size);
            advanceCursor(x, y, size, w);

            if (spec.type) {
                const uint8_t* bmpT = getGlyph(spec.type, w);
                drawGlyph(x, y, bmpT, w, size);
                advanceCursor(x, y, size, w);
            }
            break;
        }
    }
}

// ============================================================
//  drawPrintfImpl — перенос по _currentWidth, startY для вертикали
// ============================================================
template<typename Display>
void TFT_Base<Display>::drawPrintfImpl(int16_t x, int16_t y, int fontSize,
                                       const char* format, va_list& args, 
                                       uint32_t textColor, uint32_t bgColor) {
    
    // 1. Сохраняем старые цвета
    uint32_t oldText888 = _currentColor888;
    uint16_t oldText = _currentColor;
    uint16_t oldBg = _bgColor;
    bool     oldMasked  = _maskedText;
    // 2. Устанавливаем новый цвет текста
    _currentColor888 = textColor;
    _currentColor = rgb888_to_565(textColor);

        // 3. Настройка фона (единая логика для всех платформ)
    _maskedText = (bgColor == TRANSPARENT);
    if (!_maskedText) {
        _bgColor = rgb888_to_565(bgColor);
    }

    // 4. Защита от чайника (белый на белом)
    if (_currentColor == _bgColor && !_maskedText) {
        _bgColor = (_currentColor == 0xFFFFFF) ? 0x000000 : 0xFFFFFF;
    }

    // 5. Основной цикл вывода
    int16_t startX = x;
    int16_t startY = y;
    int16_t cursorX = x;
    int16_t cursorY = y;

    #if TFT_USE_VERTICAL_TEXT
    auto wrap = [&](void) {
        if (_verticalText) { cursorY = startY; cursorX += 7 * fontSize + 2; }
        else               { cursorX = startX; cursorY += 7 * fontSize + 2; }
    };
    #else
    auto wrap = [&](void) {
        cursorX = startX; cursorY += 7 * fontSize + 2;
    };
    #endif

    auto fits = [&](uint8_t w) -> bool {
    #if TFT_USE_VERTICAL_TEXT
        if (_verticalText) return (cursorY + 7 * fontSize) <= _currentHeight;
    #endif
        return (cursorX + w * fontSize) <= _currentWidth;
    };

    const char* p = format;
    while (*p) {
        char c = *p;

        if (c == '\n') { wrap(); p++; continue; }
                if (c == '\r') {
        #if TFT_USE_VERTICAL_TEXT
            if (_verticalText) cursorY = startY;
            else               cursorX = startX;
        #else
            cursorX = startX;
        #endif
            p++;
            continue;
        }

        if (c == '\t') {
            for (int t = 0; t < 4; t++) {
                uint8_t w = 0;
                const uint8_t* bmp = getGlyph(' ', w);
                if (!fits(w)) wrap();
                drawGlyph(cursorX, cursorY, bmp, w, fontSize);
                advanceCursor(cursorX, cursorY, fontSize, w);
            }
            p++;
            continue;
        }

        if (c == '[' && p[1] == '#') {
            const char* q = p + 2;
            uint16_t id = 0;
            bool hasDigit = false;
            while (*q >= '0' && *q <= '9') {
                id = id * 10 + (*q - '0');
                hasDigit = true;
                q++;
                if (id > 255) break;
            }
            if (hasDigit && *q == ']') {
                TFTGlyphRef ref = TFT_GetGlyphByID((uint8_t)(id & 0xFF));
                uint8_t w = ref.w ? ref.w : 4;
                if (!fits(w)) wrap();
                if (ref.bmp) {
                    drawGlyph(cursorX, cursorY, ref.bmp, w, fontSize);
                } else {
                    uint8_t qw = 0;
                    const uint8_t* qbmp = getGlyph('?', qw);
                    drawGlyph(cursorX, cursorY, qbmp, qw, fontSize);
                    w = qw;
                }
                advanceCursor(cursorX, cursorY, fontSize, w);
                p = q + 1;
                continue;
            }
        }

        if (c == '%') {
            FormatSpec spec;
            p = parseFormat(p + 1, spec);
            drawSpec(cursorX, cursorY, fontSize, spec, args);
            continue;
        }

#if TFT_UTF8_SUPPORT
        if ((uint8_t)c >= 0x80) {
            uint16_t unicode = utf8ToUnicode(p);
            uint8_t w = 0;
            const uint8_t* bmp = getGlyphUnicode(unicode, w);
            if (!fits(w)) wrap();
            drawGlyph(cursorX, cursorY, bmp, w, fontSize);
            advanceCursor(cursorX, cursorY, fontSize, w);
            continue;
        }
#endif

        {
            uint8_t w = 0;
            const uint8_t* bmp = getGlyph(c, w);
            if (!fits(w)) wrap();
            drawGlyph(cursorX, cursorY, bmp, w, fontSize);
            advanceCursor(cursorX, cursorY, fontSize, w);
        }
        p++;
    }

    // 6. Возвращаем старые цвета
    _currentColor888 = oldText888;
    _currentColor = oldText;
    _bgColor = oldBg;
    _maskedText      = oldMasked;
}
