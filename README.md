![I²C Doctor Image](/images/i2c_doctor_docs_hero.jpg)

# I²C Doctor

The I²C Doctor is an embedded diagnostic tool to analyze, debug, scan, and stress-test the physical state of your I²C bus. Instead of only showing waveforms, the diagnostics formulate specific recommendations in plain English.

This repository contains the firmware for the **I²C Doctor** (made by **HALENG**).

> **Pre-assembled units:** Ready-to-use I²C Doctor units (tested & calibrated) and accessories are available in the [shop](https://i2c-doctor.com/shop.html?utm_source=github&utm_medium=readme).

## Links

- **Website:** [i2c-doctor.com](https://i2c-doctor.com/?utm_source=github&utm_medium=readme)
- **Documentation:** [i2c-doctor.com/docs](https://i2c-doctor.com/docs.html?utm_source=github&utm_medium=readme)
- **Downloads:** [i2c-doctor.com/downloads](https://i2c-doctor.com/downloads.html?utm_source=github&utm_medium=readme)
- **Firmware changelog:** [i2c-doctor.com/changelog_fw](https://i2c-doctor.com/changelog_fw.html?utm_source=github&utm_medium=readme)
- **Shop:** [i2c-doctor.com/shop](https://i2c-doctor.com/shop.html?utm_source=github&utm_medium=readme) (pre-assembled units & accessories)
- **Building from source:** [BUILD.md](BUILD.md) (for ESP-IDF setup, patch instructions, and `sdkconfig` options)
- **Community & Support:** [Discord](https://discord.gg/M2CmV2arQ3)

## Some technical notes

### Rise Time Accuracy

The I²C Doctor achieves an accuracy better than **75 ns @ 240 MHz** by comparing `tRise_100pF` and `tRise_470pF`, rather than relying solely on raw 240 MHz sampling.

### Hardware Safety & Bus Interactivity

To prevent damage to connected target peripherals, the primary I²C pins (`GPIO_I2C_SDA` / `GPIO_I2C_SCL`) are never driven as active push-pull `OUTPUT HIGH`. They operate strictly in open-drain mode or as high-impedance (`High-Z`) inputs.

For rise-time overhead measurements and short-circuit detection, `GPIO_T_RISE_SDA` and `GPIO_T_RISE_SCL` are temporarily driven `OUTPUT HIGH` under strict timing and current limits. A dual-stage series resistance of at least **200 Ω** (100 Ω internal + 100 Ω external protection resistor) limits current:

**Rise Time Measurement:**
- **Pulse Duration:** Max. 21 µs (`TIMEOUT_CYCLES`)
- **Peak Current:** ~13.4 mA (worst-case active slave pull-down)
- **Energy Dissipation:** < 1 µW / < 1 µJ per pulse (within standard IC latch-up and ESD limits)


**Short-Circuit Detection:**
- **Duration:** ~10 ms (ADC measurement)
- **Current Limiting:** ESP32 drive strength set to `GPIO_DRIVE_CAP_0` (~10 mA max)
- **Power Dissipation:** ~200 µW / ~2.4 µJ per test (negligible thermal effect on target ICs)

## License & Trademarks

- **Firmware:** Licensed under the [BSD 3-Clause License](LICENSE).
- **Hardware & Schematics:** Copyright © 2026 HALENG. Schematics provided in PDF format are for documentation purposes only.
- **Trademarks:** "HALENG" and "I²C Doctor" are trademarks of HALENG. Clause 3 of the BSD 3-Clause license prohibits using these names or logos to endorse or promote derived or commercial products without prior written consent.
- **Third-party software:** Includes `qrcodegen` by Project Nayuki (MIT License, [nayuki.io](https://www.nayuki.io/page/qr-code-generator-library)) and LVGL font files based on Noto Sans and Roboto (SIL Open Font License 1.1; LVGL tooling/components under their respective open-source licenses).

---

made by

[![HALENG Logo](/images/haleng_logo_520x126.jpg)](https://haleng.ch)
