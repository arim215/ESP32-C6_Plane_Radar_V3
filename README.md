# Plane Radar v3

Firmware for an **ESP32-C6 Seed Xiao** with a **2.1″ round GC9B72** display (360x360): a live ADS-B radar centred on your location. This is a reworked copy of [MatixYo/ESP32-Plane-Radar](https://github.com/MatixYo/ESP32-Plane-Radar) and [resusone/ESP32-Plane-Radar-v2](https://github.com/resusone/ESP32-Plane-Radar-v2) — different hardware and wiring, same Wi-Fi setup, some new settings on settings page.

<p align="center">
  <img src="docs/plane-radar-timelapse.gif" width="400" alt="Time-lapse of the radar on the round display, tracking about ten aircraft at the 100 km range">
</p>

Screens rendered by the desktop simulator:

![Setup and status screens](docs/screens-setup.png)
![Radar screens](docs/screens-radar.png)

## Features

- Live ADS-B radar centred on your location, with ranges from 5 to 150 km
- Settings page with Wi-Fi setup, location, display options and diagnostics
- Optional labels for aircraft model, altitude and ground speed
- Adjustable screen brightness
- **New:** firmware updates over Wi-Fi from the settings page, with progress on the page and the radar screen

## Build and update

There are two ways to put firmware on the board:

| Method | When to use it | Settings |
|---|---|---|
| USB cable | First install, the switch to the OTA partition layout, or recovery | Kept with PlatformIO Upload, erased by the merged image |
| Over the air (OTA) | Every later update, from the web page | Kept |

### Set up once

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. In **Extensions**, install **PlatformIO IDE**, then restart VS Code if asked.
3. Choose **File → Open Folder** and pick the folder that contains `platformio.ini`.
4. Wait for PlatformIO to download the ESP32 tools and libraries. The first time takes several minutes and needs internet.

### Compile

1. Click **Build** (the check mark in the bottom bar), or open **PlatformIO: New Terminal** and run `pio run`.
2. Wait for `SUCCESS`. The output is in `.pio/build/xiao_c6/`:

| File | Use |
|---|---|
| `firmware.bin` | OTA updates from the web page |
| `firmware-merged.bin` | Web flasher over USB, at address `0x0`. Create it with `pio run -t merge` |

The app must fit in one 1.875 MB slot. The `Flash:` line at the end of the build shows how much is used.

If you edit `data/portal.html`, just build again. It is compressed and embedded automatically.

### Update by USB cable

1. Connect the XIAO with a USB-C data cable (some cables only charge).
2. Click **Upload** (the arrow in the bottom bar), or run `pio run -t upload`.
3. To watch the log, run `pio device monitor` (115200 baud).

If the upload can't connect, hold **BOOT**, tap **RESET**, release **BOOT**, and upload again. Press **RESET** when it finishes.

**Upgrading from a version without OTA:** do one USB upload first, because the partition table changed and OTA can't replace it. Don't erase the flash if you want to keep your settings.

### Flash without PlatformIO

Use a merged image (`firmware-merged.bin`) with [esptool-js](https://espressif.github.io/esptool-js/) in Chrome or Edge:

1. Hold **BOOT**, tap **RESET**, release **BOOT**.
2. Connect, choose the file, set the address to **`0x0`** and program. Chip is ESP32-C6, 4 MB.
3. Press **RESET**.

The merged image overwrites the saved settings, so set up Wi-Fi and location again afterwards. Older release files don't include OTA; build a new one.

`./scripts/merge-firmware.sh` builds and copies the merged image to `release/plane-radar-v3.bin`.

### Update over the air (OTA)

1. Optional: change `kFirmwareVersion` in `include/config.h` so you can confirm the update.
2. Build the project.
3. On a device on the same Wi-Fi, open **`http://plane-radar.local`** (or the radar's IP address).
4. Under **Upload new firmware**, choose `.pio/build/xiao_c6/firmware.bin`. The `.pio` folder is hidden on macOS and Linux; in the file picker press **Cmd+Shift+.** (Mac) or **Ctrl+H** (Linux).
5. Press **Upload firmware**. Keep the radar powered and the page open.
6. The radar restarts, and the page shows the version now running.

Do **not** upload `firmware-merged.bin`; the radar rejects it. A failed or interrupted upload leaves the current firmware in place.

A file that uploads correctly but crashes, or breaks Wi-Fi or the web page, has to be fixed over USB. There is no guaranteed automatic rollback.

## First run

1. The screen shows a QR code. Scan it with your phone to join the **`PlaneRadar-Setup`** network (or join it by hand). The settings page opens by itself; if it doesn't, browse to **`http://192.168.4.1`**.
2. Pick your Wi-Fi (2.4 GHz only), enter the password, press **Connect**.
3. The radar shows **Connected** with its address. From then on the settings page is at **`http://plane-radar.local`** or that address, from any device on the same Wi-Fi.
4. Set **Your location**. Until you do, the radar uses a rough estimate from your internet address, which can be a suburb or a whole city out.

## Seeing no aircraft?

The line under the centre of the radar tells you which case you're in:

| On screen | Meaning |
|---|---|
| `7 aircraft` | Feed is working; that many are in view. |
| `0 aircraft` + "Nothing within 37 km" | Feed is working, the sky near you is just empty. Tap **BOOT** for a wider range. |
| `Weak Wi-Fi` (red) | Updates are failing and the signal is below about -78 dBm. Move the radar closer to the router. |
| `Connect failed`, `Timed out`, `HTTP 4xx` … (red) | The feed can't be reached. |
| `Wi-Fi lost` (red) | Dropped off the network; it rejoins by itself. |

The settings page says the same in plain words, lists every aircraft with its distance and bearing, and has the raw numbers under **Connection details**.

If aircraft appear, then stop moving and vanish after about 45 seconds, the radar has stopped receiving updates. Weak Wi-Fi is the usual cause: every update is a fresh secure connection, which needs a reasonable signal. The info screen (hold BOOT about 1 s) shows the signal strength.

The original firmware defaulted to a 10 km ring centred on Amsterdam. Away from an airport there is often nothing airborne that close, so v2 defaults to a 50 km ring and goes out to 150 km.

## BOOT button

| Press | Does |
|---|---|
| Tap | Next range (5 · 10 · 15 · 25 · 50 · 100 · 150 km) |
| Hold about 1 s | Info screen: Wi-Fi, address, feed status, location |
| Hold 3 s, release | Setup mode (keeps your settings). Tap to cancel. |
| Keep holding 10 s | Erase everything |

## Settings page

- **Right now** — verdict, aircraft list, connection details
- **Wi-Fi** — scan, signal strength, change network
- **Your location** — type or paste coordinates, search a town, or estimate from your internet address
- **Radar display** — range, km/miles, aircraft model, altitude, speed, number of labels, runways, aircraft on the ground, data source, Wi-Fi transmit power, red/blue swap, screen brightness
- **Upload new firmware** — update over Wi-Fi with `firmware.bin`
- **Device** — restart, erase

If aircraft show as blue rather than red, toggle **Swap red and blue**.

## What changed from v1

- Own captive portal instead of WiFiManager; QR code on the setup screen; clear connected / failed screens with the reason.
- Feed status on the radar, on the info screen and on the web page.
- Ranges up to 150 km. The feed reply is parsed one aircraft at a time, so wide ranges don't run out of memory; the nearest 64 are kept.
- Wi-Fi transmit power adapts to the signal: 8.5 dBm (kind to the Super Mini's antenna) when the router is close, up to 17 dBm when it is far.
- The settings page is served from its own task and gzipped, so a slow browser connection can't stall the radar.
- Falls back from adsb.fi to adsb.lol after repeated failures.
- Labels are limited to the nearest few and never overlap; symbols shrink when the screen is crowded.
- Aircraft vanish after 45 s without data instead of coasting forever.
- Dead-reckoning corrected for longitude away from the equator.
- Holding BOOT no longer wipes location and settings unless you keep holding.

## What changed from v2

- Modified to make it work with a Xiao Seeed Studio ESP32-C6
- Modified to work with a 2.1" TFT round GC9B72 display
- Added option to dim display
- Added toggle to show Altitude, Speed, Aircraft model in the settings page


## What's new in 2.1.0

- OTA updates from the settings page
- Two app slots in `partitions/plane_radar.csv`
- Uploads are checked to be an ESP32-C6 app image and verified before use
- Aircraft updates pause while firmware uploads

## Wiring

| Display | ESP32-C6 | Label |
|---------|----------|-------|
| VCC | 3V3 |
| GND | GND |
| RST | GPIO 0 | D0
| CS | GPIO 2 | D2
| DC | GPIO 1 | D1
| SDA (MOSI) | GPIO 22 | D4
| SCL (SCLK) | GPIO 23 | D5
| BL | GPIO 21 | D3

## Data and privacy

Aircraft data comes from [adsb.fi](https://opendata.adsb.fi/) and [adsb.lol](https://adsb.lol/); your coordinates are sent to them with each request. The first-run location estimate asks ip-api.com. Place search on the settings page runs in your browser against open-meteo.com. The settings page has no password: anyone on your Wi-Fi (or the setup network) can open it, change settings and upload firmware.
