/*
 * Pycom LoPy4 variant (ESP32 + SX1276), on Pycom Expansion Board 3.x
 *
 * Pin config proven working on real hardware (flashed & booted, RF95 init success).
 * Based on the community LoPy4/FiPy Meshtastic config:
 * https://meshtastic.discourse.group/t/pycom-lopy4-basic-functionality/5993
 *
 * Notes:
 *  - SX1276 LoRa (RF95-compatible). All DIO pins are bridged through a diode
 *    network to a single GPIO (23), so DIO0/1/2 all map to GPIO23.
 *  - LORA_RESET is not connected on Pycom boards (-1).
 *  - WS2812 RGB LED is on GPIO0 (also the ESP32 boot strap pin / P2).
 *  - Flashing requires manual bootloader entry: tie P2 (GPIO0) to GND, press Reset.
 *    The expansion board has no esptool auto-reset circuitry.
 */

// No GPS on the LoPy4 module
#undef GPS_RX_PIN
#undef GPS_TX_PIN

// I2C (exposed on the expansion board headers)
#define I2C_SDA 12
#define I2C_SCL 13

// On-board WS2812 RGB LED (GPIO0 / P2)
#define HAS_NEOPIXEL
#define NEOPIXEL_COUNT 1
#define NEOPIXEL_DATA 0
#define NEOPIXEL_TYPE (NEO_GRB + NEO_KHZ800)

// LoRa radio - SX1276 (RF95 compatible)
#define USE_RF95

// SPI pins for LoRa
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS 18

// All DIO wired through diode bridge to GPIO23
#define LORA_DIO0 23
#define LORA_DIO1 23
#define LORA_DIO2 23

// RESET not connected on LoPy4
#define LORA_RESET -1
