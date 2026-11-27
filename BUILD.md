# Building the I²C Doctor Firmware

## Toolchain (ESP32)

### ESP-IDF ([espressif/esp-idf](https://github.com/espressif/esp-idf))

Target framework version: **v6.0** (`release/v6.0` branch).

#### Setup

Follow the official documentation at [docs.espressif.com](https://docs.espressif.com/projects/esp-idf/en/release-v6.0/esp32s3/index.html):

```bash
git clone git@github.com:espressif/esp-idf.git
git checkout release/v6.0
git submodule update --init --recursive

```

### ESP-IDF Patch: Custom I²C Probe Speed

In ESP-IDF (v6.x), `i2c_master_probe()` uses a hardcoded bus frequency of 100 kHz. To scan I²C devices at the configured target bus frequency (e.g., 400 kHz) without triggering unwanted register writes, `i2c_master_probe_with_speed` extends the IDF core component.

Apply the patch included in this repository to your ESP-IDF installation:

```bash
cd "$IDF_PATH"
git apply /path/to/i2c_doctor/patches/i2c_probe_speed.patch

```

### `sdkconfig` Changes (`idf.py menuconfig`)

* **Serial flasher config** -> Flash SPI mode: `QIO`
* **Serial flasher config** -> Flash SPI speed: `80 MHz`
* **Serial flasher config** -> Flash size: `4 MB`
* **Partition Table** -> Partition Table: Two large OTA partitions
* **Component config** -> ESP System Settings -> CPU frequency: `240 MHz`
* **Component config** -> FreeRTOS -> Kernel -> `configTICK_RATE_HZ`: `1000`

**Deployment / Release settings:**

* **Compiler Options** -> Optimization Level: Optimize for performance (`-O2`)
* **Compiler Options** -> Assertion level: Disabled
* **Component config** -> Log -> Log Level -> Default log verbosity: `Error` (instead of `Info`)
