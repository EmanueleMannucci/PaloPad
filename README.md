# PaloPad

**PaloPad** is a custom 3×3 USB macropad with mechanical switches, a rotary encoder and an OLED display, built around an Arduino Pro Micro. Every key can be programmed to do whatever you want: shortcuts, key combinations, media controls or opening apps.

<p align="center"><img src="images/palopad.jpg" alt="The finished PaloPad" width="420"></p>

## Features

- 9 mechanical keys (MX style), all freely configurable
- Rotary encoder with push button
- 128×32 OLED display that shows the last action and, when idle, an animated logo
- Recognised by the computer as a standard USB keyboard: no driver needed
- Skips the ads on Spotify Free: with one key, or automatically with the included macOS app ([how to set it up](#skipping-ads-on-spotify-free))
- Custom 2-layer PCB, 60 × 79 mm
- 3D printed case and keycaps

![Animation shown on the OLED display](images/oled-animation.gif)

*Preview of the display animation, rendered from the firmware code.*

## Repository contents

| Path | Contents |
| --- | --- |
| `firmware/PaloPad/` | Arduino sketch and display animation |
| `spotify/` | macOS app that skips the ads on Spotify Free, and the script used by key S7 |
| `hardware/` | KiCad 9 project: schematic and PCB (the 3D models of the single components are not included) |
| `production/` | Gerber and drill files (zip), BOM, component positions, netlist |
| `3d_model/PaloPad.step` | 3D model of the complete macropad |
| `images/` | photos, renders and display preview |

## Configuring the keys

The keys do not have fixed functions: they do what the sketch tells them to. They are numbered like this:

```text
S1 S2 S3
S4 S5 S6
S7 S8 S9
```

This is the current configuration, made for macOS and KiCad:

| Control | Current function | Shortcut sent |
| --- | --- | --- |
| S1 | KiCad: run ERC (schematic) or DRC (PCB) | Cmd + Shift + R, then Enter |
| S2 | KiCad: back to the pointer | Esc |
| S3 | KiCad: draw wire (schematic) or route track (PCB) | Cmd + Shift + W |
| S4 | Screenshot of an area | Cmd + Shift + 4 |
| S5 | Copy | Cmd + C |
| S6 | Paste | Cmd + V |
| S7 | Restart Spotify and [skip the ad](#skipping-ads-on-spotify-free) on Spotify Free | Ctrl + Option + Cmd + P |
| S8 | Desktop on the left | Ctrl + Left arrow |
| S9 | Desktop on the right | Ctrl + Right arrow |
| Encoder, turn | Volume up / down | media keys |
| Encoder, press | Mute | media key |

S1, S3 and S7 use shortcuts that must also be assigned on the computer (in KiCad, in the macOS keyboard settings or in the Shortcuts app).

To change a key, open `PaloPad.ino`, find its `case` in `handleKeyPress()` and edit two lines: the shortcut to send and the text to show on the display. For example, to make S5 undo instead of copy:

```cpp
case 5:
  // Undo: Cmd + Z
  pressComboChar(KEY_LEFT_GUI, 'z');
  setAction("Undo");
  break;
```

These functions are ready to use:

| Function | What it does | Example |
| --- | --- | --- |
| `pressKey(key)` | one special key | `pressKey(KEY_ESC)` |
| `pressComboChar(mod, 'x')` | modifier + character | `pressComboChar(KEY_LEFT_GUI, 'c')` |
| `pressCombo2Char(mod1, mod2, 'x')` | 2 modifiers + character | `pressCombo2Char(KEY_LEFT_GUI, KEY_LEFT_SHIFT, '4')` |
| `pressCombo3Char(mod1, mod2, mod3, 'x')` | 3 modifiers + character | see S7 in the sketch |
| `pressComboKey(mod, key)` | modifier + special key | `pressComboKey(KEY_LEFT_CTRL, KEY_LEFT_ARROW)` |
| `openMacApp("Name")` | opens a macOS app through Spotlight | `openMacApp("KiCad")` |

On Windows and Linux use `KEY_LEFT_CTRL` instead of `KEY_LEFT_GUI` (Cmd) for common shortcuts such as copy and paste. The encoder functions are in `readRotary()` and `readRotaryButton()`.

## Skipping ads on Spotify Free

This part is optional and works on macOS only. It closes Spotify, opens it again in the background and presses play: the ad is gone and the music starts again after a few seconds. Everything is in `spotify/`:

| File | What it does |
| --- | --- |
| `skip_spotify_ads.applescript` | app that stays open in the background, recognises the ads and restarts Spotify by itself (3 times per minute at most) |
| `restart_spotify.applescript` | script started by key S7: it restarts Spotify and also opens the app, if it is closed |
| `install.sh` | builds and installs the app |
| `icon.icns` | icon of the app |

**App.** With Spotify already installed, open the Terminal in the repository folder and run:

```bash
bash spotify/install.sh
```

The app is called *Salta Pubblicita Spotify* ("skip Spotify ads" in Italian) and is installed in the `Applications` folder inside your home folder. When macOS asks for permission to control Spotify, click **Allow**. To start it at every login, add it in System Settings → General → Login Items. It writes what it does, including the tracks played, to `~/Library/Logs/SkipSpotifyAds.log`, only on your Mac.

**Key S7.**

1. In the Shortcuts app, open Settings → Advanced and turn on **Allow Running Scripts**.
2. Create a new shortcut, add the **Run AppleScript** action and replace its text with the contents of `restart_spotify.applescript`.
3. In the shortcut details choose **Add Keyboard Shortcut** and press S7 on the macropad (Ctrl + Option + Cmd + P).
4. Close the shortcut window and press S7 to try it. When macOS asks for permission, click **Allow**.

This project is not affiliated with Spotify. Spotify's user guidelines do not allow skipping ads: use it at your own risk.

## Uploading the firmware

1. Install the Arduino IDE and, from the Library Manager, **HID-Project**, **Adafruit GFX Library** and **Adafruit SSD1306**.
2. Open `firmware/PaloPad/PaloPad.ino`.
3. Connect the macropad and select **Arduino Micro** or **Arduino Leonardo** as the board (same ATmega32U4 microcontroller) and its port.
4. Click Upload.

If the display stays off, check its I2C address: the sketch uses `0x3C`, some modules use `0x3D`.

## Hardware

### Components

| Qty | Component | Reference |
| --- | --- | --- |
| 1 | Arduino Pro Micro (ATmega32U4) | U1 |
| 9 | MX-style mechanical switches | S1–S9 |
| 9 | 1N4148 diodes, through-hole (DO-35) | D1–D9 |
| 1 | EC11 rotary encoder with push button | SW1 |
| 1 | 128×32 SSD1306 OLED display, I2C | J2 |

### Connections

| Signal | Arduino pin |
| --- | --- |
| Columns 1, 2, 3 | 4, 5, 6 |
| Rows 1, 2, 3 | 7, 8, 9 |
| Encoder A, B | 1 (TX), 0 (RX) |
| Encoder push button | 10 |
| OLED SDA, SCL | 2, 3 |

The 9 keys are wired as a 3×3 matrix, so they need 6 pins instead of 9. The sketch pulls one row low at a time and reads the columns, which are kept high by the internal pull-ups: a column that reads low means that the key at that crossing is pressed. The diode in series with each key stops current from flowing back through other pressed keys, which would cause false readings.

### PCB

| Front | Back |
| --- | --- |
| ![PCB, front](images/pcb-front.jpg) | ![PCB, back](images/pcb-back.jpg) |

The board is 60 × 79 mm, 1.6 mm thick, with 2 copper layers and three 2.1 mm mounting holes. The switches, display, encoder and Pro Micro go on the front, the diodes on the back: the band on each diode (cathode) goes to the square pad. All parts are through-hole and can be soldered by hand.

To order the PCB, upload `production/PaloPad_gerbers.zip` to a manufacturer.

## Case

The case and keycaps are 3D printed. These are some renders of the design:

| Blue | Red | Yellow |
| --- | --- | --- |
| ![Blue version](images/render-blue-top.png) | ![Red version](images/render-red-top.png) | ![Yellow version](images/render-yellow-top.png) |

| Side views | |
| --- | --- |
| ![Side view 1](images/render-yellow-side1.png) | ![Side view 2](images/render-yellow-side2.png) |

## Authors

| Name | Contribution |
| --- | --- |
| [Emanuele Maria Mannucci](https://www.linkedin.com/in/emanuele-mannucci-53985b41a/) | electronics: schematic, PCB design, Arduino firmware, component integration, soldering and functional testing |
| [Alberto Luciano Mannucci](https://www.linkedin.com/in/albertolucianomannucci/) | enclosure: case and keycap design, 3D modelling, 3D printing and adaptation to the PCB and components |

## License

© 2026 Emanuele Maria Mannucci and Alberto Luciano Mannucci – Palo Industries

- Hardware (KiCad files, production files), 3D model, case design, images and documentation: [CERN Open Hardware Licence v2 – Permissive](LICENSE) (CERN-OHL-P-2.0)
- Software (firmware in `firmware/` and Spotify scripts in `spotify/`): [MIT License](LICENSE-MIT)
- The KiCad symbols and footprints of the switches, diodes, display and Pro Micro come from the ScottoKicad library in [ScottoKeebs](https://github.com/joe-scotto/scottokeebs) by Joe Scotto and keep their original licenses.
- The Palo Industries name and logo are not covered by these licences: remove them if you make or sell boards based on this design.

If you use or build on PaloPad, a mention of the project and its authors is appreciated.
