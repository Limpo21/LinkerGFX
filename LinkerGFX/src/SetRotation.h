// ============================================================
//  LinkerGFX — <SetRotation.h>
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
//  SetRotation — установка поворота экрана
//
//  Поведение:
//   - _rotation сохраняется ВСЕГДА (даже до begin()).
//   - MADCTL шлётся только если _initialized (через _display.setRotation).
//     До begin() поворот применится в initSequence()/initStep()
//     (драйвер сам зовёт madctlFor(_rotation) при инициализации).
//   - После смены MADCTL кэш адресного окна сбрасывается.
//   - Содержимое RAM дисплея НЕ очищается — оно просто
//     отображается в новой ориентации. Координаты — в новой системе.
//
//  Возврат:
//   true  — поворот сохранён (и применён, если _initialized).
//   false — неверный аргумент (rotation > 3).
//
//  MADCTL-таблица — в драйвере дисплея: _display.madctlFor(r)
//  (с учётом TFT_MADCTL_BGR: 0x00 для RGB, 0x08 для BGR).
// ============================================================


template<typename Display>
bool TFT_Base<Display>::SetRotation(uint8_t rotation) {
    if (rotation > 3) return false;

    // Сохраняем ВСЕГДА — даже до begin().
    _rotation = rotation & 0x03;

    // До инициализации MADCTL не шлём: применится в initSequence()/initStep().
    if (!_initialized) return true;

    // MADCTL шлёт драйвер (Display), без CS — CS держит TFT_Base.
    _display.t.csLow();
    _display.setRotation(_rotation);
    _display.t.csHigh();

    if (_rotation % 2 == 0) {
        _currentWidth  = _display.W;
        _currentHeight = _display.H;
    } else {
        _currentWidth  = _display.H;
        _currentHeight = _display.W;
    }

    // Сброс кэша адресного окна — координаты теперь другие.
    _lastX1 = _lastY1 = _lastX2 = _lastY2 = -1;
    return true;
}