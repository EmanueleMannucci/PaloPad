// Palo Industries logo animation for SSD1306 128x32, computed in real time.
// The logo is stored only once, split into 3 layers: text, top line, diagonal stroke.
// Usage: paloDrawFrame(display, f) with f from 0 to PALO_FRAMES - 1, after display.clearDisplay().

#pragma once
#include <avr/pgmspace.h>
#include <Adafruit_SSD1306.h>

// TEXT layer: 104x11 pixels starting at (0, 9), 143 bytes
#define PALO_TEXT_X0 0
#define PALO_TEXT_Y0 9
#define PALO_TEXT_WB 13
#define PALO_TEXT_H  11
const unsigned char paloTextBits[] PROGMEM = {
  0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x04, 0x00, 0x30, 0x00, 0x06, 0x0f, 0xc7, 0x1c,
  0x3f, 0x06, 0xe3, 0x7e, 0x31, 0x9f, 0xff, 0xfd, 0xdf, 0x9f, 0x0f, 0xcf, 0x18, 0x7f, 0x06, 0xe7,
  0x7f, 0x73, 0xbf, 0xff, 0xfd, 0xdf, 0xbf, 0x1c, 0xcf, 0x18, 0xe3, 0x0e, 0xf6, 0x67, 0x73, 0xb0,
  0x39, 0xcd, 0x98, 0x30, 0x1c, 0xdb, 0x38, 0xe3, 0x0c, 0xf6, 0xe7, 0x63, 0x78, 0x39, 0xdd, 0xbe,
  0x78, 0x1f, 0xdb, 0x38, 0xc3, 0x0d, 0xf6, 0xe7, 0x63, 0x3c, 0x31, 0xfb, 0xbf, 0x3c, 0x1f, 0xbb,
  0x30, 0xc7, 0x0d, 0xbe, 0xc7, 0xe7, 0x1e, 0x31, 0xb3, 0xbe, 0x1e, 0x38, 0x3f, 0x31, 0xc6, 0x1d,
  0xbc, 0xc6, 0xe7, 0x0e, 0x73, 0xb3, 0x30, 0x0e, 0x38, 0x7f, 0x71, 0xce, 0x1d, 0x9d, 0xde, 0xee,
  0x0e, 0x73, 0xb3, 0x70, 0x0e, 0x30, 0x63, 0x7e, 0xfc, 0x1b, 0x9d, 0xfc, 0xfe, 0xfc, 0x63, 0x37,
  0x7e, 0xfc, 0x30, 0xc3, 0x7e, 0x78, 0x1b, 0x1d, 0xf0, 0x78, 0xf8, 0x63, 0x37, 0x7e, 0xf8,
};

// LINE layer: 128x4 pixels starting at (0, 4), 64 bytes
#define PALO_LINE_X0 0
#define PALO_LINE_Y0 4
#define PALO_LINE_WB 16
#define PALO_LINE_H  4
const unsigned char paloLineBits[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xff, 0xfc,
  0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xfc,
  0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf8,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xf0,
};

// DIAG layer: 32x20 pixels starting at (96, 7), 80 bytes
#define PALO_DIAG_X0 96
#define PALO_DIAG_Y0 7
#define PALO_DIAG_WB 4
#define PALO_DIAG_H  20
const unsigned char paloDiagBits[] PROGMEM = {
  0x00, 0x00, 0x03, 0xe0, 0x00, 0x00, 0x07, 0xc0, 0x00, 0x00, 0x0f, 0x80, 0x00, 0x00, 0x1f, 0x00,
  0x00, 0x00, 0x7e, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x00, 0x01, 0xf0, 0x00, 0x00, 0x03, 0xe0, 0x00,
  0x00, 0x07, 0xc0, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x00,
  0x00, 0x78, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00,
  0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
};

#define PALO_TEXT_XMAX 103   // rightmost column of the text
#define PALO_LINE_XMIN 1
#define PALO_LINE_END  125
#define PALO_DIAG_YMIN 7
#define PALO_DIAG_YMAX 26

// ================= PHASE DURATIONS (in frames) =================
// With updateOLED every 70 ms: 122 frames = about 8.5 seconds
#define PALO_P_COMET 12   // the comet draws the top line
#define PALO_P_DIAG   6   // goes down along the diagonal stroke
#define PALO_P_PART  22   // the particles build the text
#define PALO_P_HOLD  60   // still logo with pulse and glitch
#define PALO_P_WIND  16   // the wind blows the logo away
#define PALO_P_BLANK  6   // blank screen before starting again
#define PALO_FRAMES (PALO_P_COMET + PALO_P_DIAG + PALO_P_PART + PALO_P_HOLD + PALO_P_WIND + PALO_P_BLANK)

// ================= READING THE LAYERS =================
// Goes through the lit pixels of a layer only (skips empty bytes) and calls fn(x, y) for each one.
template <typename F>
static void paloEach(const unsigned char* bits, int16_t x0, int16_t y0, uint8_t wb, uint8_t h, F fn) {
  const unsigned char* p = bits;
  for (uint8_t r = 0; r < h; r++) {
    for (uint8_t c = 0; c < wb; c++) {
      uint8_t b = pgm_read_byte(p++);
      if (!b) continue;
      int16_t x = x0 + c * 8;
      for (uint8_t m = 0x80; m; m >>= 1, x++) {
        if (b & m) fn(x, (int16_t)(y0 + r));
      }
    }
  }
}

#define PALO_EACH_TEXT(fn) paloEach(paloTextBits, PALO_TEXT_X0, PALO_TEXT_Y0, PALO_TEXT_WB, PALO_TEXT_H, fn)
#define PALO_EACH_LINE(fn) paloEach(paloLineBits, PALO_LINE_X0, PALO_LINE_Y0, PALO_LINE_WB, PALO_LINE_H, fn)
#define PALO_EACH_DIAG(fn) paloEach(paloDiagBits, PALO_DIAG_X0, PALO_DIAG_Y0, PALO_DIAG_WB, PALO_DIAG_H, fn)

// reads a single pixel of a layer (used only for a few points per frame)
static bool paloBit(const unsigned char* bits, int16_t x0, int16_t y0, uint8_t wb, uint8_t h, int16_t x, int16_t y) {
  x -= x0;
  y -= y0;
  if (x < 0 || y < 0 || y >= h || x >= wb * 8) return false;
  uint8_t b = pgm_read_byte(&bits[y * wb + (x >> 3)]);
  return b & (0x80 >> (x & 7));
}

static bool paloLine(int16_t x, int16_t y) { return paloBit(paloLineBits, PALO_LINE_X0, PALO_LINE_Y0, PALO_LINE_WB, PALO_LINE_H, x, y); }
static bool paloDiag(int16_t x, int16_t y) { return paloBit(paloDiagBits, PALO_DIAG_X0, PALO_DIAG_Y0, PALO_DIAG_WB, PALO_DIAG_H, x, y); }

// repeatable pseudo-random number: the same pixel always has the same "random position"
static uint16_t paloRnd(uint16_t i, uint8_t salt) {
  uint16_t v = i * 40503u + salt * 25173u + 13849u;
  v ^= v >> 7;
  v *= 0x2C1Bu;
  v ^= v >> 9;
  return v;
}

// highest row of the line in column x (used by the comet head and by the pulse)
static int16_t paloLineTop(int16_t x) {
  for (int16_t y = PALO_LINE_Y0; y < PALO_LINE_Y0 + PALO_LINE_H; y++) {
    if (paloLine(x, y)) return y;
  }
  return PALO_LINE_Y0;
}

// average column of the diagonal stroke in row y
static int16_t paloDiagX(int16_t y) {
  int16_t sum = 0, n = 0;
  for (int16_t x = PALO_DIAG_X0; x < PALO_DIAG_X0 + PALO_DIAG_WB * 8; x++) {
    if (paloDiag(x, y)) { sum += x; n++; }
  }
  return n ? sum / n : PALO_DIAG_X0;
}

// point j of the path: first the line (left to right), then the diagonal stroke (top to bottom)
#define PALO_PATH_LINE (PALO_LINE_END - PALO_LINE_XMIN + 1)
#define PALO_PATH_LEN  (PALO_PATH_LINE + PALO_DIAG_YMAX - PALO_DIAG_YMIN + 1)
static void paloPathPoint(int16_t j, int16_t &x, int16_t &y) {
  if (j < PALO_PATH_LINE) {
    x = PALO_LINE_XMIN + j;
    y = paloLineTop(x);
  } else {
    y = PALO_DIAG_YMIN + (j - PALO_PATH_LINE);
    x = paloDiagX(y);
  }
}

// ================= PHASES =================
static void paloComet(Adafruit_SSD1306 &d, int16_t k) {
  int16_t head = (k + 1) * (PALO_LINE_END + 1) / PALO_P_COMET;
  PALO_EACH_LINE([&](int16_t x, int16_t y) {
    if (x < head - 4 || (x < head && (x % 2) == 0)) d.drawPixel(x, y, SSD1306_WHITE);  // dotted trail
  });
  int16_t hy = paloLineTop(head < PALO_LINE_END ? head : PALO_LINE_END);
  d.fillRect(head, hy - 1, 3, 3, SSD1306_WHITE);   // bright head
}

static void paloDiagDraw(Adafruit_SSD1306 &d, int16_t k) {
  PALO_EACH_LINE([&](int16_t x, int16_t y) { d.drawPixel(x, y, SSD1306_WHITE); });
  int16_t yl = PALO_DIAG_YMIN + (k + 1) * (PALO_DIAG_YMAX - PALO_DIAG_YMIN) / PALO_P_DIAG;
  PALO_EACH_DIAG([&](int16_t x, int16_t y) {
    if (y <= yl) d.drawPixel(x, y, SSD1306_WHITE);
  });
  int16_t hx = paloDiagX(yl);
  d.drawFastHLine(hx - 1, yl, 3, SSD1306_WHITE);   // cross-shaped head
  d.drawFastVLine(hx, yl - 1, 3, SSD1306_WHITE);
  if (k < 2) {                                      // spark at the corner
    int16_t cx = PALO_LINE_END - 1, cy = PALO_DIAG_YMIN + 1;
    int16_t r = 3 + 2 * k, q = r - 1;
    d.drawPixel(cx + r, cy, SSD1306_WHITE); d.drawPixel(cx - r, cy, SSD1306_WHITE);
    d.drawPixel(cx, cy + r, SSD1306_WHITE); d.drawPixel(cx, cy - r, SSD1306_WHITE);
    d.drawPixel(cx + q, cy + q, SSD1306_WHITE); d.drawPixel(cx - q, cy + q, SSD1306_WHITE);
    d.drawPixel(cx + q, cy - q, SSD1306_WHITE); d.drawPixel(cx - q, cy - q, SSD1306_WHITE);
  }
}

static void paloParticles(Adafruit_SSD1306 &d, int16_t k) {
  PALO_EACH_LINE([&](int16_t x, int16_t y) { d.drawPixel(x, y, SSD1306_WHITE); });
  PALO_EACH_DIAG([&](int16_t x, int16_t y) { d.drawPixel(x, y, SSD1306_WHITE); });
  uint16_t i = 0;
  PALO_EACH_TEXT([&](int16_t tx, int16_t ty) {
    int16_t sx = paloRnd(i, 1) & 127;              // random start
    int16_t sy = paloRnd(i, 2) & 31;
    i++;
    // the left side arrives first: delay from 0 to about 9 frames, in sixteenths of a frame
    // (tx * 144 / 103 computed as tx * 179 / 128: 16-bit math only, much faster on the AVR)
    uint16_t delay = ((uint16_t)tx * 179u) >> 7;
    int16_t num = k * 16 - (int16_t)delay;
    int16_t e = 0;                                  // flight progress, from 0 to 256
    if (num > 0) {
      uint16_t u = ((uint16_t)num * 93u) >> 6;      // 11 frames of flight: num * 16 / 11
      if (u >= 256) e = 256;
      else {
        uint16_t r = 256 - u;                       // slows down on arrival: e = 256 - r^3
        uint16_t r2 = (r * r) >> 8;
        e = 256 - (int16_t)((r2 * r) >> 8);
      }
    }
    int16_t x = sx + (((tx - sx) * e) >> 8);
    int16_t y = sy + (((ty - sy) * e) >> 8);
    d.drawPixel(x, y, SSD1306_WHITE);
  });
}

static void paloHold(Adafruit_SSD1306 &d, int16_t k) {
  int16_t g = k % 30;
  bool glitch = (g == 20 || g == 21);
  int16_t gy = 10 + (g - 20) * 5;                  // 3-row band shifted sideways
  int16_t shift = (k & 1) ? 4 : -3;

  auto draw = [&](int16_t x, int16_t y) {
    if (glitch && y >= gy && y < gy + 3) x += shift;
    d.drawPixel(x, y, SSD1306_WHITE);
  };
  PALO_EACH_TEXT(draw);
  PALO_EACH_LINE(draw);
  PALO_EACH_DIAG(draw);

  if (g == 21) d.drawFastHLine(2, 15, 102, SSD1306_INVERSE);   // inverted row

  // pulse: a dark 4-pixel segment running along the line and the diagonal stroke
  int16_t pos = (k * 6) % (PALO_PATH_LEN + 40);
  for (int16_t j = pos - 4; j < pos; j++) {
    if (j < 0 || j >= PALO_PATH_LEN) continue;
    int16_t px, py;
    paloPathPoint(j, px, py);
    d.drawFastVLine(px, py - 1, 3, SSD1306_BLACK);
  }
}

static void paloWind(Adafruit_SSD1306 &d, int16_t k) {
  uint16_t i = 0;
  auto blow = [&](int16_t x, int16_t y) {
    uint16_t v = paloRnd(i, 3);
    i++;
    uint8_t speed = 2 + (((v & 0xFF) * 5) >> 8);    // random speed from 2 to 6
    int16_t start = ((128 - x) * 5) >> 3;           // the right side leaves first (in sixteenths of a frame)
    int16_t t = k * 16 - start;
    if (t < 0) t = 0;
    uint16_t t2 = ((uint16_t)t * (uint16_t)t) >> 8;
    int16_t dx = (t2 * speed) >> 1;                 // speeds up
    if (t > 48 && (v >> 12) < 5) y--;               // about one pixel in three rises a little
    if (x + dx < 128) d.drawPixel(x + dx, y, SSD1306_WHITE);
  };
  PALO_EACH_TEXT(blow);
  PALO_EACH_LINE(blow);
  PALO_EACH_DIAG(blow);
}

// ================= FUNCTION TO CALL =================
// Draws frame f (from 0 to PALO_FRAMES - 1). Call it after display.clearDisplay().
void paloDrawFrame(Adafruit_SSD1306 &d, int16_t f) {
  if (f < PALO_P_COMET) { paloComet(d, f); return; }
  f -= PALO_P_COMET;
  if (f < PALO_P_DIAG) { paloDiagDraw(d, f); return; }
  f -= PALO_P_DIAG;
  if (f < PALO_P_PART) { paloParticles(d, f); return; }
  f -= PALO_P_PART;
  if (f < PALO_P_HOLD) { paloHold(d, f); return; }
  f -= PALO_P_HOLD;
  if (f < PALO_P_WIND) { paloWind(d, f); return; }
  // last phase: blank screen
}
