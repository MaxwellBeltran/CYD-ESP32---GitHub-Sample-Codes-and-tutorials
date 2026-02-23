# CYD-ESP32---GitHub-Sample-Codes-and-tutorials
Sample Codes and step by step tutorial

# TRIOE Node Interface v2.0.3 — CYD-ESP32

**A touchscreen UI demo for the ESP32 Cheap Yellow Display (CYD), built for Parallax Edutech / TRIOE.**

This project displays a branded interface on the ESP32-2432S028R (commonly known as the "Cheap Yellow Display" or CYD) — a low-cost ESP32 board with a built-in 2.8" TFT touchscreen. Tap the screen to cycle through three color themes: Light, Dark, and Purple.

---

## Table of Contents

1. [What You'll Build](#what-youll-build)
2. [What You'll Need](#what-youll-need)
3. [Step 1 — Install Arduino IDE](#step-1--install-arduino-ide)
4. [Step 2 — Add ESP32 Board Support](#step-2--add-esp32-board-support)
5. [Step 3 — Install Required Libraries](#step-3--install-required-libraries)
6. [Step 4 — Configure TFT_eSPI](#step-4--configure-tft_espi)
7. [Step 5 — Upload the Sketch](#step-5--upload-the-sketch)
8. [How the Code Works](#how-the-code-works)
9. [Pin Mapping Quick Reference](#pin-mapping-quick-reference)
10. [Troubleshooting](#troubleshooting)
11. [Customization Ideas](#customization-ideas)
12. [License](#license)

---

## What You'll Build

When you power on the board, you'll see:

1. **Boot animation** — The TRIOE diamond logo animates onto a navy-blue screen, followed by a "READY" message.
2. **Main interface** — A header bar reading "PARALLAX EDUTECH" with the TRIOE logo, a status bar showing the current theme, two logo display zones, and a footer with instructions.
3. **Touch interaction** — Tap the **left half** of the screen to go to the previous theme; tap the **right half** to go to the next theme. A ripple animation appears where you touch.

The three display modes are:

| Mode | Background | Accent |
|------|-----------|--------|
| Light Mode | White | Blue |
| Dark Mode | Deep Navy | White |
| Purple Mode | Dark Purple | Light Purple |

---

## What You'll Need

### Hardware

| Item | Notes |
|------|-------|
| **ESP32-2432S028R** (CYD board) | The "Cheap Yellow Display." A single board with an ESP32, a 2.8" 320×240 TFT (ILI9341 driver), and an XPT2046 resistive touchscreen — all pre-wired. Available on AliExpress, Amazon, etc. for around $7–15 USD. |
| **USB Micro-B cable** | For power and programming. Make sure it's a **data cable**, not a charge-only cable. |
| **Computer** | Windows, macOS, or Linux. |

### Software

| Software | Version | Purpose |
|----------|---------|---------|
| Arduino IDE | 2.x (recommended) | Code editor and uploader |
| ESP32 Board Package | 2.x or 3.x | Lets Arduino IDE compile for ESP32 |
| TFT_eSPI library | Latest | Drives the TFT display |
| XPT2046_Touchscreen library | Latest | Reads touch input |

---

## Step 1 — Install Arduino IDE

If you already have Arduino IDE installed, skip to Step 2.

1. Go to [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software).
2. Download the **Arduino IDE 2.x** installer for your operating system.
3. Run the installer and follow the on-screen prompts.
4. Launch Arduino IDE once installation is complete.

---

## Step 2 — Add ESP32 Board Support

The Arduino IDE doesn't know about ESP32 chips by default. You need to add Espressif's board package.

1. In Arduino IDE, go to **File → Preferences** (on macOS: **Arduino IDE → Settings**).
2. In the **"Additional boards manager URLs"** field, paste this URL:

   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```

   If there are already other URLs in the field, separate them with a comma.

3. Click **OK**.
4. Go to **Tools → Board → Boards Manager** (or click the board icon in the left sidebar on IDE 2.x).
5. Search for **"esp32"**.
6. Find **"esp32 by Espressif Systems"** and click **Install**. This may take a few minutes.
7. Once installed, go to **Tools → Board** and select **"ESP32 Dev Module"**.

---

## Step 3 — Install Required Libraries

This sketch depends on two libraries. Install them through the Arduino Library Manager.

### 3a — TFT_eSPI

1. Go to **Sketch → Include Library → Manage Libraries** (or click the library icon in the left sidebar).
2. Search for **"TFT_eSPI"** by Bodmer.
3. Click **Install**.

### 3b — XPT2046_Touchscreen

1. Still in the Library Manager, search for **"XPT2046_Touchscreen"** by Paul Stoffregen.
2. Click **Install**.

> **Note:** The `SPI.h` library is built into the Arduino core — you do not need to install it separately.

---

## Step 4 — Configure TFT_eSPI

This is the most important step and the one most beginners miss. The TFT_eSPI library needs to know which display driver and pins your board uses. The CYD uses the **ILI9341** driver.

### Where is the config file?

The file you need to edit is called `User_Setup.h` and it lives inside the TFT_eSPI library folder. Its location depends on your OS and IDE version:

| OS | Typical path |
|----|-------------|
| Windows | `C:\Users\<you>\Documents\Arduino\libraries\TFT_eSPI\User_Setup.h` |
| macOS | `~/Documents/Arduino/libraries/TFT_eSPI/User_Setup.h` |
| Linux | `~/Arduino/libraries/TFT_eSPI/User_Setup.h` |

### What to change

Open `User_Setup.h` in any text editor and make these changes. You can comment out every existing `#define` for driver and pins, then add the following block at the top (below the initial comments):

```cpp
// ---- CYD (ESP32-2432S028R) Configuration ----

#define ILI9341_DRIVER

#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// Display SPI pins (directly wired on the CYD PCB)
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  12
#define TFT_BL   21   // Backlight pin

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000
```

> **Important:** Make sure no other driver `#define` (like `ST7789_DRIVER`) is uncommented. Only `ILI9341_DRIVER` should be active.

Save the file.

---

## Step 5 — Upload the Sketch

1. **Open the sketch** — In Arduino IDE, go to **File → Open** and select the `CYD-esp32.ino` file.

2. **Connect the board** — Plug the CYD into your computer via USB.

3. **Select the correct port** — Go to **Tools → Port** and choose the COM port that appeared when you plugged in the board (e.g., `COM3` on Windows, `/dev/cu.usbserial-*` on macOS, `/dev/ttyUSB0` on Linux).

   > If no port appears, you may need to install the **CH340** or **CP2102** USB-to-serial driver. Search for "CH340 driver" for your OS and install it.

4. **Board settings** — Make sure these are set under the **Tools** menu:

   | Setting | Value |
   |---------|-------|
   | Board | ESP32 Dev Module |
   | Upload Speed | 921600 (or 115200 if upload fails) |
   | Flash Frequency | 80MHz |
   | Flash Mode | QIO |
   | Partition Scheme | Default 4MB with spiffs |
   | Port | *(your port)* |

5. **Upload** — Click the **→ (Upload)** button or press `Ctrl+U` / `Cmd+U`.

6. **Watch it boot** — After uploading, the board resets automatically. You should see the boot animation, then the main interface. Open **Tools → Serial Monitor** (set baud rate to **115200**) to see debug output.

---

## How the Code Works

Here's a plain-English walkthrough of what the sketch does, section by section.

### Hardware Configuration (Lines 8–16)

Defines the GPIO pins for the **XPT2046 touchscreen controller**. These are separate from the display pins (which are set in `User_Setup.h`). The touchscreen uses its own SPI bus (VSPI) so it doesn't conflict with the display.

### Color Palette (Lines 22–42)

All colors are stored as **RGB565** 16-bit values (the format the ILI9341 expects). They're organized in a `Colors` namespace for cleanliness.

### UI Layout (Lines 48–76)

Named constants for every position and size on screen: header height, logo positions, touch zone boundaries, footer position. Changing these numbers lets you rearrange the UI without digging through drawing code.

### State Management (Lines 110–215)

A `UIState` class tracks:

- **Current display mode** (Light / Dark / Purple) — stored as an enum.
- **Color getters** — `getBackgroundColor()`, `getAccentColor()`, `getLogoColor()`, etc., which return the right color for the current mode.
- **Mode cycling** — `cycleModeForward()` and `cycleModeBackward()` rotate through modes.

This pattern keeps all theme logic in one place instead of scattering `if/else` blocks throughout the drawing code.

### Setup and Loop (Lines 238–254)

- `setup()` prints a banner to Serial, initializes hardware, and runs the boot animation.
- `loop()` just calls `handleTouchInput()` on every iteration — the board sits idle until you touch the screen.

### Initialization (Lines 260–274)

Initializes the TFT display and the touchscreen on separate SPI buses. The screen rotation is set to `1` (landscape, USB port on the left).

### Boot Sequence (Lines 280–313)

A simple startup animation: the TRIOE diamond logo grows from size 0 to 50 in steps of 5, then the company name and a "READY" message appear. This runs once on power-up.

### UI Rendering (Lines 319–417)

Four functions draw the full interface:

- `renderHeader()` — Colored bar at the top with the logo and "PARALLAX EDUTECH" text.
- `renderStatusBar()` — Shows the current mode name and three dots indicating which mode is active.
- `renderContent()` — Draws two TRIOE logos (one normal, one inside an inverted circle) and "< PREV" / "NEXT >" labels.
- `renderFooter()` — Small instruction text at the bottom.

### Logo Drawing (Lines 419–454)

`drawTrioeLogo()` draws the TRIOE brand mark: a diamond outline (four lines drawn with configurable stroke thickness) with a T-shaped beam inside. It's fully scalable — pass any `size` and `color`.

### Touch Handling (Lines 460–516)

- Reads the raw touch coordinates from the XPT2046 sensor.
- Maps them from the sensor's range (~200–3700) to screen pixels (0–320 and 0–240).
- Determines if the touch was on the **left half** (previous mode) or **right half** (next mode).
- Shows a ripple animation at the touch point.
- Debounces input with a 250ms cooldown to prevent accidental double-taps.

---

## Pin Mapping Quick Reference

### Display (TFT — set in User_Setup.h)

| Function | GPIO |
|----------|------|
| MOSI | 13 |
| SCLK | 14 |
| CS | 15 |
| DC | 2 |
| RST | 12 |
| Backlight | 21 |

### Touchscreen (XPT2046 — set in the sketch)

| Function | GPIO |
|----------|------|
| MOSI | 32 |
| MISO | 39 |
| CLK | 25 |
| CS | 33 |
| IRQ | 36 |

---

## Troubleshooting

### "No port available" or board not detected

- Use a **data-capable** USB cable (not charge-only).
- Install the **CH340** driver: [Windows/Mac download](http://www.wch-ic.com/downloads/CH341SER_ZIP.html).
- Try a different USB port.

### White/blank screen after upload

- Double-check `User_Setup.h` — the **ILI9341_DRIVER** must be uncommented and pin definitions must match the CYD board.
- Make sure no other driver define is active.
- Verify `SPI_FREQUENCY` is set to `40000000`.

### Touch is not responding

- Confirm the touchscreen pins in the sketch match: CLK=25, MISO=39, MOSI=32, CS=33, IRQ=36.
- These are hard-wired on the CYD — don't change them.

### Touch coordinates seem wrong / inverted

- The `setRotation()` value for both the display and touchscreen must match. This sketch uses rotation `1`.
- If touch is mirrored, try adjusting the `map()` ranges in `handleTouchInput()`.

### Upload fails or times out

- Lower the upload speed to **115200** in **Tools → Upload Speed**.
- Hold the **BOOT** button on the board while clicking Upload, release after "Connecting..." appears.

### Compilation errors about TFT_eSPI

- Make sure you installed the library via Library Manager (Step 3a).
- Make sure you edited `User_Setup.h` inside the correct TFT_eSPI folder.
- If you have multiple Arduino library folders, check which one your IDE is actually using via **File → Preferences → Sketchbook location**.

---

## Customization Ideas

Once you've got the demo running, here are some things to try:

- **Add more themes** — Add a new value to the `DisplayMode` enum, update the `UIState` color getters, and extend `cycleModeForward()` / `cycleModeBackward()`.
- **Change the branding** — Swap "PARALLAX EDUTECH" and "TRIOE" for your own text. Modify `drawTrioeLogo()` or replace it entirely with your own logo drawing function.
- **Add new screens** — Introduce a screen/page system. Use touch zones to navigate between different pages (e.g., a settings screen, a sensor readout screen).
- **Display sensor data** — The ESP32 has plenty of free GPIO pins. Connect a temperature sensor, light sensor, or any I2C/SPI device and display live readings on screen.
- **Add Wi-Fi features** — The ESP32 has built-in Wi-Fi. Fetch data from an API and display it, or create a simple web server to control the display remotely.

---

## File Structure

```
CYD-esp32/
├── CYD-esp32.ino       ← Main sketch (this file)
└── README.md           ← You are here
```

---

## License

This project is part of the **TRIOE / Parallax Edutech** ecosystem. Refer to the project maintainers for license and usage terms.
