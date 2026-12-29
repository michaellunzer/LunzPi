# LunzPi on ESPHome

Runs the LunzPi clock on an Adafruit Matrix Portal S3 instead of a Raspberry Pi.
Home Assistant supplies the weather and plays the music on another speaker.

![Clock faces](preview/faces.png)

## Parts

- Adafruit Matrix Portal S3, plugged into the 32x16 panel's HUB75 input
- The existing 5 V panel supply
- The existing MCP23017 and five pads, on the board's STEMMA QT connector (3.3 V, address 0x20)
- A passive buzzer between A2 and GND, for the backup alarm

Pad wiring is the same as in `5pad_MCP.py`: 7 previous, 6 next, 5 play, 4 volume down, 3 volume up.

## Setup

1. Copy this folder into your ESPHome config folder.
2. Copy `secrets.example.yaml` to `secrets.yaml` and fill it in. If you already have a `secrets.yaml`, add these entries to it.
3. In `lunzpi.yaml`, set `media_player`, `weather` and `playlist` at the top.
4. Connect the board over USB and run `esphome run lunzpi.yaml`.
5. Add the device in Home Assistant, then turn on **Allow the device to perform Home Assistant actions** in its ESPHome options. Without that, the pads and alarm music do nothing.

If the panel shows scrambled rows or wrong colors, try the `scan_wiring` and `shift_driver` options of the
[hub75 display](https://esphome.io/components/display/hub75/).

## Using it

| Press | Normally | While the alarm rings |
| --- | --- | --- |
| Play pad, or the board's UP button | Pause or resume, or start the playlist | Dismiss (music keeps playing) |
| Next pad, or the board's DOWN button | Next track | Snooze 9 minutes |
| Any other pad | Its own job | Snooze 9 minutes |

Set the alarm time, weekdays-only and night mode hours from Home Assistant.

The alarm starts the playlist, and the buzzer joins after 2 minutes if nobody responds. If Home Assistant is
offline, the buzzer sounds straight away. The time is lost if the board loses power, and it needs Wi-Fi to get it back.

## Changing the clock face

All drawing is in `lunzpi_face.h`. `preview/preview.yaml` renders it on a PC without the panel.
