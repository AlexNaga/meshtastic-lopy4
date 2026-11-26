# Pycom LoPy4 / FiPy on Expansion Board 3.x

Community/DIY ESP32 + SX1276 variant. Verified on an 8 MB LoPy4 with a Pycom Expansion Board 3.x.

## Constraints

- USB CDC is both the Meshtastic API and the only console. Raw firmware logs corrupt CLI protobuf framing, so `platformio.ini` sets `DEBUG_MUTE` for this variant. Temporarily remove it only when debugging over a separate UART.
- The Expansion Board 3 PIC can enter firmware-update mode over USB (orange LED). No P2/GPIO0 jumper is needed. Reset, S1, and Safe Boot do not enter the ESP32 ROM bootloader.
- `pycom-fwtool-cli` requires a script named `script_8MB` on 8 MB boards. Naming it `script` falls back to legacy script2 and fails with `Timed out waiting for packet content`.
- Do not add an erase command to the flash script. Use raw writes only.

## Build

```bash
export APP_VERSION=$(bin/buildinfo.py long)
pio run -e lopy4 -t mtjson
```

The `-t mtjson` target also emits `.pio/build/lopy4/firmware-lopy4-<ver>.mt.json` with partition offsets and MD5s.

## Back up first

A full backup includes firmware, LittleFS, NVS, and config block. It is needed to restore the previous firmware exactly.

```bash
FW=pycom-fwtool-cli
PORT=/dev/ttyACM0
BACKUP=/path/to/lopy4-full-backup.bin

$FW -p "$PORT" -s 921600 -x copy -p all -f "$BACKUP" -b
$FW -p "$PORT" -s 921600 exit
```

`-x` leaves the board in PIC mode; `exit` returns it to normal boot. Treat the backup as sensitive: it may contain Wi-Fi credentials.

## Build the flash package

The factory image goes at `0x0`, LittleFS at `0x300000`, and the rest of the first 4 MB is padded with `0xFF`.

```bash
python3 - <<'PY'
from pathlib import Path

build = Path('.pio/build/lopy4')
factory = max(build.glob('firmware-lopy4-*.factory.bin'), key=lambda p: p.stat().st_mtime).read_bytes()
littlefs = max(build.glob('littlefs-lopy4-*.bin'), key=lambda p: p.stat().st_mtime).read_bytes()

img = bytearray(b'\xff' * (4 * 1024 * 1024))
img[0:len(factory)] = factory
img[0x300000:0x300000 + len(littlefs)] = littlefs
Path('image.bin').write_bytes(img)
PY

PKG=$(mktemp -d)
mv image.bin "$PKG/"
printf '%s\n' '[ ["w", "0x0", "image.bin"] ]' > "$PKG/script_8MB"
tar -czf /tmp/lopy4-flash.tar.gz -C "$PKG" script_8MB image.bin
```

## Flash

```bash
$FW -p "$PORT" -s 921600 flash -t /tmp/lopy4-flash.tar.gz
$FW -p "$PORT" -s 921600 exit   # only if the LED is still orange
```

If the flash fails with `Timed out waiting for packet header`, power-cycle or re-attach the USB connection and retry; this was transient during testing.

## After flashing

```bash
meshtastic --info
meshtastic --get lora.region
meshtastic --nodes
```

- Set `lora.region` to `EU_868` for EU operation.
- The BLE fixed PIN is `123456`.
- On Android, forget any old MeshCore bond for the same MAC address before connecting. A stale bond makes the app sit at "Connecting" even with the correct PIN.
- There is no GPS on this module; leave position unset unless an external GPS is wired.

Restoring the full backup is not just a `w` at `0x0`: the config block needs a package using the `o` overwrite command.
