# KSP Controller Project

Arduino Uno R4 WiFi hardware controller for [Kerbal Space Program](https://kerbalspaceprogram.com/) via [Kerbal Simpit](https://github.com/Simpit-team/KerbalSimpitRevamped).

## Stage button

Press a breadboard button to activate the next stage in KSP.

| Button | Arduino |
|--------|---------|
| Leg 1  | D2      |
| Leg 2  | GND     |

Serial speed: **115200 baud** (must match `GameData/KerbalSimpit/Settings.cfg`).

## Build and upload

**PlatformIO (Cursor / VS Code):**

```bash
pio run -t upload
```

**Arduino IDE:** Open `KSP_Stage_Button/KSP_Stage_Button.ino`, select **Arduino Uno R4 WiFi**, install the [KerbalSimpit Arduino library](https://github.com/Simpit-team/KerbalSimpitRevamped-Arduino), then upload.

Close KSP (or release the Simpit serial port) before uploading.
