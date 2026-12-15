// ============================================================
//  LinkerGFX — <Linker_Port.h>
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
#ifndef LINKER_PORT_H
#define LINKER_PORT_H

// ============================================================
//  Linker_Port — стыковочный узел (контракты)
// ============================================================
//
//  1. Контракт Transport (драйвер платы: GPIO + SPI)
//  2. Контракт Display (драйвер дисплея: команды, окно, пиксели)
//
//  Реализации:
//    - Transport: TFT_Driver_AVR.h (AVRDriver), ESP32S3_Driver.h, ...
//    - Display:   ST7735_Driver.h (TFT_Display_ST7735), GC9A01_Driver.h, ...
//
//  ВАЖНО: CS (csLow/csHigh) держит ВЫЗЫВАЮЩИЙ (TFT_Base), а не Display.
//  Display только дёргает dcLow/dcHigh + spiTransfer. Это сохраняет
//  скорость старой монолитной версии (1× csLow/csHigh на пакет).
//
//  Файл НЕ зависит от STL (<type_traits>):
//  на AVR-GCC его нет, а на ESP-IDF/STM32CubeIDE он есть,
//  но мы хотим ОДИН код для всех платформ.
// ============================================================

#if defined(TFT_PLATFORM_NO_ARDUINO)
    #include <stdint.h>
    #include <stddef.h>
    #include <string.h>
    #include <stdarg.h>
#else
    #include <Arduino.h>
#endif

// ============================================================
//  1. КОНТРАКТ TRANSPORT (драйвер платы)
// ============================================================
//
//  Transport должен предоставить:
//   void     spiInit();
//   uint8_t  spiTransfer(uint8_t b);
//   void     csLow();   void csHigh();
//   void     dcLow();   void dcHigh();
//   void     rstLow();  void rstHigh();
//   void     delayMs(uint16_t ms);
//   uint32_t millis();
//
//  ОПЦИОНАЛЬНО (флаги):
//   static constexpr bool HAS_BUF_TRANSFER = false;
//   static constexpr bool HAS_TRANSACTION  = false;
//   void     spiTransferBuf(const uint8_t* buf, size_t len);
//   void     spiBegin();   void spiEnd();
//
//  ОПЦИОНАЛЬНО (быстрый путь, флаг HAS_PIXEL_TRANSFER):
//   static constexpr bool HAS_PIXEL_TRANSFER = false;
//   void     spiTransferPixels(const uint16_t* buf, size_t count); // count в ПИКСЕЛЯХ
//   void     spiFillPixels(uint16_t color, size_t count);          // count в ПИКСЕЛЯХ
//
//  Если HAS_PIXEL_TRANSFER = true, Display::writePixels/writeFill
//  вызывают spiTransferPixels/spiFillPixels вместо побайтовой
//  отправки через spiTransferBuf/spiTransfer.
// ============================================================

// ============================================================
//  2. КОНТРАКТ DISPLAY (драйвер дисплея)
// ============================================================
//
//  Display должен предоставить:
//   static constexpr uint16_t W;   // ширина в портрете
//   static constexpr uint16_t H;   // высота в портрете
//   Transport& t;                  // ПУБЛИЧНАЯ ссылка на транспорт
//   void initSequence();           // полная инициализация (без CS)
//   bool initStep(uint8_t step);   // один шаг; true = инициализация завершена
//   uint16_t initStepDelay(uint8_t step); // задержка ПОСЛЕ шага, мс
//   void setWindow(x1, y1, x2, y2);// CASET/RASET/RAMWR (без CS)
//   void writePixels(const uint16_t* buf, uint32_t count); // без CS
//   void writeFill(uint16_t color, uint32_t count);        // без CS
//   void setRotation(uint8_t r);   // MADCTL (без CS)
//   uint8_t madctlFor(uint8_t r);  // байт MADCTL для поворота r
//
//  CS — НЕ трогает. CS держит TFT_Base вокруг пакета.
//  Задержки между шагами initStep — на стороне TFT_Base (millis),
//  значения берутся из initStepDelay(step).
// ============================================================

// ============================================================
//  namespace linker — compile-time проверки контрактов
//  Всё существует ТОЛЬКО на этапе компиляции.
//  В RAM/Flash не попадает ничего.
// ============================================================

namespace linker {

// ---------- свои true/false/void_t (без STL) ----------
template<bool B> struct bool_constant { static constexpr bool value = B; };
typedef bool_constant<true>  true_type;
typedef bool_constant<false> false_type;

template<typename...> struct make_void { typedef void type; };
template<typename... Ts> using void_t = typename make_void<Ts...>::type;

// ============================================================
//  Детекторы Transport
// ============================================================

template<typename T, typename = void>
struct has_spiInit : false_type {};
template<typename T>
struct has_spiInit<T, void_t<decltype(static_cast<void (T::*)()>(&T::spiInit))>> : true_type {};

template<typename T, typename = void>
struct has_spiTransfer : false_type {};
template<typename T>
struct has_spiTransfer<T, void_t<decltype(static_cast<uint8_t (T::*)(uint8_t)>(&T::spiTransfer))>> : true_type {};

template<typename T, typename = void>
struct has_csLow : false_type {};
template<typename T>
struct has_csLow<T, void_t<decltype(static_cast<void (T::*)()>(&T::csLow))>> : true_type {};

template<typename T, typename = void>
struct has_csHigh : false_type {};
template<typename T>
struct has_csHigh<T, void_t<decltype(static_cast<void (T::*)()>(&T::csHigh))>> : true_type {};

template<typename T, typename = void>
struct has_dcLow : false_type {};
template<typename T>
struct has_dcLow<T, void_t<decltype(static_cast<void (T::*)()>(&T::dcLow))>> : true_type {};

template<typename T, typename = void>
struct has_dcHigh : false_type {};
template<typename T>
struct has_dcHigh<T, void_t<decltype(static_cast<void (T::*)()>(&T::dcHigh))>> : true_type {};

template<typename T, typename = void>
struct has_rstLow : false_type {};
template<typename T>
struct has_rstLow<T, void_t<decltype(static_cast<void (T::*)()>(&T::rstLow))>> : true_type {};

template<typename T, typename = void>
struct has_rstHigh : false_type {};
template<typename T>
struct has_rstHigh<T, void_t<decltype(static_cast<void (T::*)()>(&T::rstHigh))>> : true_type {};

template<typename T, typename = void>
struct has_delayMs : false_type {};
template<typename T>
struct has_delayMs<T, void_t<decltype(static_cast<void (T::*)(uint16_t)>(&T::delayMs))>> : true_type {};

template<typename T, typename = void>
struct has_millis : false_type {};
template<typename T>
struct has_millis<T, void_t<decltype(static_cast<uint32_t (T::*)()>(&T::millis))>> : true_type {};

// --- опциональные (быстрый путь) ---
template<typename T, typename = void>
struct has_spiTransferPixels : false_type {};
template<typename T>
struct has_spiTransferPixels<T, void_t<decltype(static_cast<void (T::*)(const uint16_t*, size_t)>(&T::spiTransferPixels))>> : true_type {};

template<typename T, typename = void>
struct has_spiFillPixels : false_type {};
template<typename T>
struct has_spiFillPixels<T, void_t<decltype(static_cast<void (T::*)(uint16_t, size_t)>(&T::spiFillPixels))>> : true_type {};

template<typename T>
struct is_transport : bool_constant<
    has_spiInit<T>::value &&
    has_spiTransfer<T>::value &&
    has_csLow<T>::value &&
    has_csHigh<T>::value &&
    has_dcLow<T>::value &&
    has_dcHigh<T>::value &&
    has_rstLow<T>::value &&
    has_rstHigh<T>::value &&
    has_delayMs<T>::value &&
    has_millis<T>::value
> {};

// ============================================================
//  Детекторы Display
// ============================================================

template<typename T, typename = void>
struct has_W : false_type {};
template<typename T>
struct has_W<T, void_t<decltype(T::W)>> : true_type {};

template<typename T, typename = void>
struct has_H : false_type {};
template<typename T>
struct has_H<T, void_t<decltype(T::H)>> : true_type {};

template<typename T, typename = void>
struct has_t_ref : false_type {};
template<typename T>
struct has_t_ref<T, void_t<decltype(T::t)>> : true_type {};

template<typename T, typename = void>
struct has_initSequence : false_type {};
template<typename T>
struct has_initSequence<T, void_t<decltype(static_cast<void (T::*)()>(&T::initSequence))>> : true_type {};

template<typename T, typename = void>
struct has_initStep : false_type {};
template<typename T>
struct has_initStep<T, void_t<decltype(static_cast<bool (T::*)(uint8_t)>(&T::initStep))>> : true_type {};

template<typename T, typename = void>
struct has_initStepDelay : false_type {};
template<typename T>
struct has_initStepDelay<T, void_t<decltype(static_cast<uint16_t (T::*)(uint8_t)>(&T::initStepDelay))>> : true_type {};

template<typename T, typename = void>
struct has_setWindow : false_type {};
template<typename T>
struct has_setWindow<T, void_t<decltype(static_cast<void (T::*)(uint16_t, uint16_t, uint16_t, uint16_t)>(&T::setWindow))>> : true_type {};

template<typename T, typename = void>
struct has_writePixels : false_type {};
template<typename T>
struct has_writePixels<T, void_t<decltype(static_cast<void (T::*)(const uint16_t*, uint32_t)>(&T::writePixels))>> : true_type {};

template<typename T, typename = void>
struct has_writeFill : false_type {};
template<typename T>
struct has_writeFill<T, void_t<decltype(static_cast<void (T::*)(uint16_t, uint32_t)>(&T::writeFill))>> : true_type {};

template<typename T, typename = void>
struct has_setRotation : false_type {};
template<typename T>
struct has_setRotation<T, void_t<decltype(static_cast<void (T::*)(uint8_t)>(&T::setRotation))>> : true_type {};

template<typename T, typename = void>
struct has_madctlFor_nonconst : false_type {};
template<typename T>
struct has_madctlFor_nonconst<T, void_t<decltype(static_cast<uint8_t (T::*)(uint8_t)>(&T::madctlFor))>> : true_type {};

template<typename T, typename = void>
struct has_madctlFor_const : false_type {};
template<typename T>
struct has_madctlFor_const<T, void_t<decltype(static_cast<uint8_t (T::*)(uint8_t) const>(&T::madctlFor))>> : true_type {};

template<typename T>
struct has_madctlFor : bool_constant<
    has_madctlFor_nonconst<T>::value || has_madctlFor_const<T>::value
> {};

template<typename T>
struct is_display : bool_constant<
    has_W<T>::value &&
    has_H<T>::value &&
    has_t_ref<T>::value &&
    has_initSequence<T>::value &&
    has_initStep<T>::value &&
    has_initStepDelay<T>::value &&
    has_setWindow<T>::value &&
    has_writePixels<T>::value &&
    has_writeFill<T>::value &&
    has_setRotation<T>::value &&
    has_madctlFor<T>::value
> {};

} // namespace linker

#endif // LINKER_PORT_H
