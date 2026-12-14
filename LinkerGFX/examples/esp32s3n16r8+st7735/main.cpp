#include <Arduino.h>

#define TFT_MADCTL_BGR 0x08
#define TFT_USE_PATCH 0
#define TFT_USE_TEXT_SPRITE 0
#define TFT_USE_OVAL_ROTATION 1
#define TFT_USE_RECT_ROTATION 1
#define TFT_USE_TRIANGLE_ROTATION 1
#define TFT_USE_WIDGETS_SPRITE 1
#define TFT_USE_PROCEDURAL_SPRITE 0
#define TFT_USE_LITE_SPRITE 1
#define TRANSPARENT 0xFFFFFFFF

#include "LinkerGFX.h"
#include "ESP32S3_Driver.h"
#include "ST7735_Driver.h"

ESP32S3Driver drv{10, 9, 14, 12, 11};
using DisplayType = TFT_Display_ST7735<ESP32S3Driver, 128, 128, 2, 3>;
DisplayType disp{drv};
using TFT = TFT_Base<DisplayType>;
TFT tft{disp};

uint8_t currentPage = 0;
uint32_t lastPageSwitch = 0;

int16_t rectX = 11, rectY = 11;
int16_t vx = 2, vy = 2;
const uint8_t RECT_W = 60;
const uint8_t RECT_H = 25;

// Буфер ровно под прямоугольник + 4 пикс отступа на скругление
const int16_t SPR_PAD = 4;
const int16_t SPR_W = RECT_W + 2 * SPR_PAD;
const int16_t SPR_H = RECT_H + 2 * SPR_PAD;
uint16_t liteBuf[SPR_W * SPR_H];

int16_t oldSprX = -1000, oldSprY = -1000;
int16_t sprX;
int16_t sprY;
// ---------- Страницы 0..4 (ваши, без изменений) ----------
void drawPage0() {
    tft.DrawClear(0x000000);
    tft.DrawPrintf(5, 5, 0xFFFF00UL, 0x000000UL, "PAGE 1: INT");
    tft.DrawPrintf(5, 25, 0xFFFFFFUL, 0x000000UL, "d=%d i=%i", -12345, 42);
    tft.DrawPrintf(5, 35, 0xFFFFFFUL, 0x000000UL, "w=[%5d] [%-5d]", 42, 42);
    tft.DrawPrintf(5, 45, 0xFFFFFFUL, 0x000000UL, "z=[%05d]", 42);
    tft.DrawPrintf(5, 65, 2, 0x00FFFFUL, 0x000000UL, "Size 2");
}
void drawPage1() {
    tft.DrawClear(0x000000);
    tft.DrawPrintf(5, 5, 0xFFFF00UL, 0x000000UL, "PAGE 2: HEX/OCT");
    tft.DrawPrintf(5, 25, 0xFFFFFFUL, 0x000000UL, "x=%x X=%X", 0xABCD, 0xABCD);
    tft.DrawPrintf(5, 35, 0xFFFFFFUL, 0x000000UL, "o=%o b=%b", 0755, 0b1010);
    tft.DrawPrintf(5, 55, 0x00FF00UL, 0x000000UL, "#x=%#x", 0xAB);
}
void drawPage2() {
    tft.DrawClear(0x000000);
    tft.DrawPrintf(5, 5, 0xFFFF00UL, 0x000000UL, "PAGE 3: FLOAT");
    tft.DrawPrintf(5, 25, 0xFFFFFFUL, 0x000000UL, "f=%f", 3.14159);
    tft.DrawPrintf(5, 35, 0xFFFFFFUL, 0x000000UL, "p=%.2f", 3.14159);
    tft.DrawPrintf(5, 45, 0xFFFFFFUL, 0x000000UL, "e=%e", 1234.5);
}
void drawPage3() {
    tft.DrawClear(0x000000);
    tft.DrawPrintf(5, 5, 0xFFFF00UL, 0x000000UL, "PAGE 4: CHAR/STR");
    tft.DrawPrintf(5, 25, 0xFFFFFFUL, 0x000000UL, "c=%c s=%s", 'A', "Hello");
    tft.DrawPrintf(5, 35, 0xFFFFFFUL, 0x000000UL, "pr=%.3s", "abcdef");
    tft.DrawPrintf(5, 55, 0xFFFFFFUL, 0x000000UL, "%%");
}
void drawPage4() {
    tft.DrawClear(0x000000);
    tft.DrawPrintf(5, 5, 0xFFFF00UL, 0x000000UL, "PAGE 5: RUSSIAN");
    tft.DrawPrintf(5, 25, 0xFFFFFFUL, 0x000000UL, "[#1][#2][#3][#4][#5]");
    tft.DrawPrintf(5, 35, 0xFFFFFFUL, 0x000000UL, "[#34][#35][#36]");
    tft.DrawPrintf(5, 55, 0x00FF00UL, 0x000000UL, "Mix: [#1] 123");
}

// ---------- Фон сетка ----------
void drawGridRect(int16_t x, int16_t y, int16_t w, int16_t h) {
    //.DrawRect(x, y, w, h, 0x000000UL);
    for (int gx = (x / 16) * 16; gx < x + w; gx += 16)
        if (gx >= x) tft.DrawLine(gx, y, gx, y + h - 1, 1, 0x8C2A00UL);
    for (int gy = (y / 16) * 16; gy < y + h; gy += 16)
        if (gy >= y) tft.DrawLine(x, gy, x + w - 1, gy, 1, 0x8C2A00UL);
}

// ---------- Страница 5: ШТАТНЫЙ LiteSprite + DrawRectRot ----------

void drawPage5() {
    sprX = rectX - SPR_PAD;
    sprY = rectY - SPR_PAD;

    // 1. Активировать область
    tft.LiteSprite(liteBuf, sprX, sprY, SPR_W, SPR_H);

    // 2. Фон (сетка) — рисуем В БУФЕР, абсолютными координатами
    //tft.DrawRect(sprX, sprY, SPR_W, SPR_H, 0x000000UL);
    for (int gx = (sprX / 16) * 16; gx < sprX + SPR_W; gx += 16)
        if (gx >= sprX) tft.DrawLine(gx, sprY, gx, sprY + SPR_H - 1, 1, 0x8C2A00UL);
    for (int gy = (sprY / 16) * 16; gy < sprY + SPR_H; gy += 16)
        if (gy >= sprY) tft.DrawLine(sprX, gy, sprX + SPR_W - 1, gy, 1, 0x8C2A00UL);

    // 3. Спрайт — абсолютные координаты
    tft.LineRectRot(rectX + RECT_W / 2, rectY + RECT_H / 2, RECT_W, RECT_H, 2, 0, 4, 0xFFB700UL);
    tft.DrawPrintf(rectX + 5, rectY + 10, 0x00FF00UL, TRANSPARENT, "LinkerGFX");

    // 4. Вывести на экран
    tft.LiteSpriteEnd();
}

void drawPage5_enter() {
    tft.DrawClear(0x000000);
    drawGridRect(1, 1, 127, 127);
    oldSprX = oldSprY = -1000;
    rectX = 10; rectY = 10; vx = 2; vy = 2;
    drawPage5();
}

// ============================================================
//  Страница 6: Анимация треугольника в LiteSprite
// ============================================================
void drawPage6() {
    int16_t sx = rectX - SPR_PAD;
    int16_t sy = rectY - SPR_PAD;
    // Клампим координаты, чтобы спрайт не вылезал за экран
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;
    if (sx + SPR_W > 128) sx = 128 - SPR_W;
    if (sy + SPR_H > 128) sy = 128 - SPR_H;

    tft.LiteSprite(liteBuf, sx, sy, SPR_W, SPR_H);

    // Фон (сетка)
    for (int gx = (sx / 16) * 16; gx < sx + SPR_W; gx += 16)
        if (gx >= sx) tft.DrawLine(gx, sy, gx, sy + SPR_H - 1, 1, 0x8C2A00UL);
    for (int gy = (sy / 16) * 16; gy < sy + SPR_H; gy += 16)
        if (gy >= sy) tft.DrawLine(sx, gy, sx + SPR_W - 1, gy, 1, 0x8C2A00UL);

    // Треугольник (уменьшен, чтобы влезал в SPR_W x SPR_H)
    int16_t cx = rectX + RECT_W / 2;
    int16_t cy = rectY + RECT_H / 2;
    tft.LineTriangle(cx, cy - 10, cx - 10, cy + 10, cx + 10, cy +10, 2, 0x00FFFFUL);

    tft.LiteSpriteEnd();
}

// ============================================================
//  Страница 7: Вращающийся овал в LiteSprite + прозрачный счетчик
// ============================================================
void drawPage7() {
    int16_t sx = rectX - SPR_PAD;
    int16_t sy = rectY - SPR_PAD;
    
    // Клампим координаты (как в прошлой правке)
    if (sx < 0) sx = 0;
    if (sy < 0) sy = 0;
    if (sx + SPR_W > 128) sx = 128 - SPR_W;
    if (sy + SPR_H > 128) sy = 128 - SPR_H;

    tft.LiteSprite(liteBuf, sx, sy, SPR_W, SPR_H);

    // Фон (сетка)
    for (int gx = (sx / 16) * 16; gx < sx + SPR_W; gx += 16)
        if (gx >= sx) tft.DrawLine(gx, sy, gx, sy + SPR_H - 1, 1, 0x8C2A00UL);
    for (int gy = (sy / 16) * 16; gy < sy + SPR_H; gy += 16)
        if (gy >= sy) tft.DrawLine(sx, gy, sx + SPR_W - 1, gy, 1, 0x8C2A00UL);

    // ЕДИНЫЙ ЦЕНТР ДЛЯ ОВАЛА И ТЕКСТА
    // Берем центр именно буфера (sx + SPR_W/2), чтобы при клампинге они не разъезжались
    int16_t centerX = sx + SPR_W / 2;
    int16_t centerY = sy + SPR_H / 2;

    // 1. Овал (вращается вокруг своей оси, центр = centerX, centerY)
    static int16_t angle = 0;
    angle = (angle + 3) % 360;
    tft.LineOval(centerX, centerY, 26, 14, 2, angle, 0xFF00FFUL);

    // 2. Счетчик (жестко привязан к тому же centerX, centerY)
    static int i = 0;
    // Сдвигаем текст немного влево и вверх от центра, чтобы он был посередине овала
    tft.DrawPrintf(centerX - 8, centerY - 3, 1, 0x00FF00UL, TRANSPARENT, "i=%3d", i);
    
    tft.LiteSpriteEnd();

    i++;
    if (i >= 256) i = 0;
}

void drawPage(uint8_t idx) {
    switch (idx) {
        case 0: drawPage0(); break;
        case 1: drawPage1(); break;
        case 2: drawPage2(); break;
        case 3: drawPage3(); break;
        case 4: drawPage4(); break;
        case 5: drawPage5_enter(); break;
        case 6: drawPage6(); break;
        case 7: drawPage7(); break;
    }
}

void setup() {
    Serial.begin(115200);
    tft.begin();
    tft.DrawClear(0x000000);
    tft.SetRotation(0);
    lastPageSwitch = millis();
    currentPage = 0;
    drawPage(0);
}

void loop() {
    // Переключение страниц
    if (currentPage < 7 && millis() - lastPageSwitch > 5000) {
        lastPageSwitch = millis();
        currentPage++;
        
        if (currentPage >= 5) {
            rectX = 11; rectY = 11; vx = 2; vy = 2;
        }
        drawPage(currentPage);
    }

    // Анимация
    if (currentPage >= 5 && currentPage <= 7) {
        static uint32_t lastMove = 0;
        if (millis() - lastMove > 30) {
            lastMove = millis();
            
            rectX += vx;
            rectY += vy;
            
            // Отскок с учетом размеров (как в твоем старом коде)
            if (rectX <= 3 || rectX + RECT_W >= 125) vx = -vx;
            if (rectY <= 3 || rectY + RECT_H >= 125) vy = -vy;
            
            if (currentPage == 5)      drawPage5();
            else if (currentPage == 6) drawPage6();
            else if (currentPage == 7) drawPage7();
        }
    }
}