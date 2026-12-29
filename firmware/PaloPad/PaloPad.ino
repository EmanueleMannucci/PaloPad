#include <Wire.h>
#include <HID-Project.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "paloindustries_anim.h"

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
bool oledOK = false;

#define OLED_ROTATION 2

// ================= PIN =================
const byte ENC_A = 1;    // Pro Micro D1 / TX0
const byte ENC_B = 0;    // Pro Micro D0 / RX1
const byte ENC_SW = 10;  // Click rotary

const byte COLS[3] = {4, 5, 6};
const byte ROWS[3] = {7, 8, 9};

// ================= DEBOUNCE =================
bool keyState[3][3];
bool lastKeyReading[3][3];
unsigned long lastDebounceTime[3][3];
const unsigned long debounceDelay = 45;

// ================= ROTARY =================
int lastA = HIGH;
unsigned long lastRotaryMove = 0;
const unsigned long rotaryDelay = 12;

bool encoderButtonState = HIGH;
bool lastEncoderButtonReading = HIGH;
unsigned long encoderButtonDebounce = 0;

// ================= OLED / STATE =================
unsigned long lastOLEDUpdate = 0;
int frame = 0;

char lastAction[24] = "Ready";
unsigned long lastActionTime = 0;

// ================= SETUP =================
void setup() {
  // Keep the RX (pin PB0) and TX (pin PD5) LEDs of the Pro Micro always off.
  // The Arduino core turns them on at every USB transfer by writing only the PORT register:
  // with the two pins set as inputs (DDR = 0) those LEDs can no longer light up.
  DDRB &= ~(1 << 0);
  PORTB &= ~(1 << 0);
  DDRD &= ~(1 << 5);
  PORTD &= ~(1 << 5);

  Serial.begin(115200);
  delay(1200);

  BootKeyboard.begin();
  Consumer.begin();

  Serial.println();
  Serial.println("================================");
  Serial.println(" PALO INDUSTRIES MACROPAD");
  Serial.println("================================");

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  lastA = digitalRead(ENC_A);

  for (byte r = 0; r < 3; r++) {
    pinMode(ROWS[r], OUTPUT);
    digitalWrite(ROWS[r], HIGH);
  }

  for (byte c = 0; c < 3; c++) {
    pinMode(COLS[c], INPUT_PULLUP);
  }

  for (byte r = 0; r < 3; r++) {
    for (byte c = 0; c < 3; c++) {
      keyState[r][c] = HIGH;
      lastKeyReading[r][c] = HIGH;
      lastDebounceTime[r][c] = 0;
    }
  }

  Wire.begin();
  oledOK = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);

  if (oledOK) {
    display.setRotation(OLED_ROTATION);
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);

    display.setCursor(0, 0);
    display.println("Palo Industries");

    display.setCursor(0, 12);
    display.println("Macropad ready");

    display.display();
    Serial.println("OLED OK");
  } else {
    Serial.println("OLED NOT found. Try 0x3D or check SDA/SCL/VCC/GND.");
  }

  Serial.println("Ready.");
}

// ================= LOOP =================
void loop() {
  scanMatrix();
  readRotary();
  readRotaryButton();
  updateOLED();
}

// ================= MATRIX =================
void scanMatrix() {
  for (byte r = 0; r < 3; r++) {
    digitalWrite(ROWS[r], LOW);
    delayMicroseconds(50);

    for (byte c = 0; c < 3; c++) {
      bool reading = digitalRead(COLS[c]);

      if (reading != lastKeyReading[r][c]) {
        lastDebounceTime[r][c] = millis();
        lastKeyReading[r][c] = reading;
      }

      if ((millis() - lastDebounceTime[r][c]) > debounceDelay) {
        if (reading != keyState[r][c]) {
          keyState[r][c] = reading;

          if (keyState[r][c] == LOW) {
            handleKeyPress(r, c);
          }
        }
      }
    }

    digitalWrite(ROWS[r], HIGH);
  }
}

// Key layout. To customize a key, change the shortcut and the OLED text in its case.
// S1 S2 S3
// S4 S5 S6
// S7 S8 S9
void handleKeyPress(byte row, byte col) {
  byte keyNumber = row * 3 + col + 1;

  Serial.print("Key pressed: S");
  Serial.println(keyNumber);

  switch (keyNumber) {
    case 1:
      // KiCad: ERC (schematic) / DRC (PCB): Cmd + Shift + R
      // (shortcut assigned in macOS > Keyboard > App Shortcuts
      //  to the menus "Electrical Rules Checker" and "Design Rules Checker")
      pressCombo2Char(KEY_LEFT_GUI, KEY_LEFT_SHIFT, 'r');
      delay(100);            // wait for the ERC/DRC window to open
      pressKey(KEY_ENTER);   // Enter = "Run ERC" / "Run DRC"
      setAction("ERC / DRC");
      break;

    case 2:
      // KiCad: back to the pointer (selection tool): Esc
      pressKey(KEY_ESC);
      setAction("Pointer");
      break;

    case 3:
      // KiCad: Draw Wires (schematic) / Route Single Track (PCB): Cmd + Shift + W
      // (alternate hotkey to assign in KiCad > Settings > Hotkeys)
      pressCombo2Char(KEY_LEFT_GUI, KEY_LEFT_SHIFT, 'w');
      setAction("Routing");
      break;

    case 4:
      // macOS area screenshot: Cmd + Shift + 4
      pressCombo2Char(KEY_LEFT_GUI, KEY_LEFT_SHIFT, '4');
      setAction("Screenshot");
      break;

    case 5:
      // Copy: Cmd + C
      pressComboChar(KEY_LEFT_GUI, 'c');
      setAction("Copy");
      break;

    case 6:
      // Paste: Cmd + V
      pressComboChar(KEY_LEFT_GUI, 'v');
      setAction("Paste");
      break;

    case 7:
      // Ctrl + Option + Cmd + P: runs a macOS Shortcut that restarts Spotify.
      // (assign this key combination to any Shortcut in the macOS Shortcuts app)
      pressCombo3Char(KEY_LEFT_CTRL, KEY_LEFT_ALT, KEY_LEFT_GUI, 'p');
      setAction("Spotify");
      break;

    case 8:
      // Desktop on the left: Ctrl + Left arrow
      pressComboKey(KEY_LEFT_CTRL, KEY_LEFT_ARROW);
      setAction("Desktop <-");
      break;

    case 9:
      // Desktop on the right: Ctrl + Right arrow
      pressComboKey(KEY_LEFT_CTRL, KEY_RIGHT_ARROW);
      setAction("Desktop ->");
      break;
  }
}

// ================= SHORTCUT HELPERS =================
void pressComboChar(KeyboardKeycode modifier, char key) {
  BootKeyboard.press(modifier);
  BootKeyboard.press(key);
  delay(80);
  BootKeyboard.releaseAll();
}

void pressCombo2Char(KeyboardKeycode modifier1, KeyboardKeycode modifier2, char key) {
  BootKeyboard.press(modifier1);
  BootKeyboard.press(modifier2);
  BootKeyboard.press(key);
  delay(80);
  BootKeyboard.releaseAll();
}

void pressCombo3Char(KeyboardKeycode modifier1, KeyboardKeycode modifier2, KeyboardKeycode modifier3, char key) {
  BootKeyboard.press(modifier1);
  BootKeyboard.press(modifier2);
  BootKeyboard.press(modifier3);
  BootKeyboard.press(key);
  delay(80);
  BootKeyboard.releaseAll();
}

void pressComboKey(KeyboardKeycode modifier, KeyboardKeycode key) {
  BootKeyboard.press(modifier);
  BootKeyboard.press(key);
  delay(80);
  BootKeyboard.releaseAll();
}

void pressKey(KeyboardKeycode key) {
  BootKeyboard.press(key);
  delay(70);
  BootKeyboard.releaseAll();
}

void openSpotlight() {
  // Spotlight: Cmd + Space
  BootKeyboard.press(KEY_LEFT_GUI);
  BootKeyboard.press(' ');
  delay(150);
  BootKeyboard.releaseAll();

  delay(700);
}

void openMacApp(const char* appName) {
  openSpotlight();

  BootKeyboard.print(appName);
  delay(500);

  pressKey(KEY_ENTER);
  delay(700);
}

// ================= ROTARY =================
void readRotary() {
  int a = digitalRead(ENC_A);

  if (a != lastA && millis() - lastRotaryMove > rotaryDelay) {
    if (a == LOW) {
      int b = digitalRead(ENC_B);

      if (b == HIGH) {
        Consumer.write(MEDIA_VOLUME_DOWN);
        Serial.println("Rotary: volume -");
        setAction("Volume -");
      } else {
        Consumer.write(MEDIA_VOLUME_UP);
        Serial.println("Rotary: volume +");
        setAction("Volume +");
      }

      lastRotaryMove = millis();
    }

    lastA = a;
  }
}

void readRotaryButton() {
  bool reading = digitalRead(ENC_SW);

  if (reading != lastEncoderButtonReading) {
    encoderButtonDebounce = millis();
    lastEncoderButtonReading = reading;
  }

  if ((millis() - encoderButtonDebounce) > debounceDelay) {
    if (reading != encoderButtonState) {
      encoderButtonState = reading;

      if (encoderButtonState == LOW) {
        Consumer.write(MEDIA_VOLUME_MUTE);
        Serial.println("Rotary click: mute");
        setAction("Mute");
      }
    }
  }
}

// ================= OLED =================
void updateOLED() {
  if (!oledOK) return;

  if (millis() - lastOLEDUpdate < 70) return;   // 70 ms = about 14 frames per second

  lastOLEDUpdate = millis();

  display.clearDisplay();

  if (millis() - lastActionTime < 1000) {
    display.setTextSize(1);

    display.setCursor(0, 0);
    display.println("Palo Industries");

    display.setCursor(0, 12);
    display.print("Action:");

    display.setCursor(0, 22);
    display.print(lastAction);
  } else {
    paloDrawFrame(display, frame);
    frame = (frame + 1) % PALO_FRAMES;   // back to 0 at the end, so frame never exceeds the limit of an int
  }

  display.display();
}

void setAction(const char* text) {
  strncpy(lastAction, text, sizeof(lastAction) - 1);
  lastAction[sizeof(lastAction) - 1] = '\0';
  lastActionTime = millis();
}