# Engineering notes

## System boundaries

The 16 MB AIPI Lite runs ESP-IDF firmware. A 4 MiB region normally used for OTA0 holds the art pack, Voice Lab personal patterns and a 516,145-byte team library. OTA1 at 0x420000 holds the executable. The field archive starts at 0x830000, with saves at 0xBB0000 and speech models at 0xD00000. More detail is in [the manual](../MANUAL.md). The team build is 4,030,848 bytes. Preserve the supplied layout.

- [Audio capture](../main/main.c) feeds 16 kHz samples to Espressif MultiNet and a [template matcher](../main/match.h). The [feature extractor](../main/acoustic.h) examines energy in 10 ms windows, estimates a noise floor, trims the utterance and encodes 30 frames of 12 signed coefficients each. Bounded dynamic time warping accommodates differences in pronunciation speed. The selected bank limits the candidate set. Uncertain names can produce choices or a retry.
- [Personal voice storage](../main/personal_voice.h) uses 342 data sectors and a recovery sector. Three examples for each of 1,025 names take 1,107,000 bytes of pattern data. The storage is unencrypted. Do not publish recovery files or raw dumps.
- [Navigation](../main/logic.h) uses per-press timing. Rapid L taps used to trigger an unintended reverse shortcut. Now each valid tap advances once. A hold repeats after 550 ms and stops at the last item in Settings and guide lists. Another tap wraps.
- [Sync](../walklink/model.h) tracks an individual, trip and cumulative credited total. The receiver credits only the difference. The radio opens for a short foreground exchange. Confirm the matching code on both devices.

## Reproduction and evidence

Run `bash verify-campaign.sh` with Clang and sanitizers from a disposable checkout. For the watch protocol set IDF_PATH to ESP-IDF with the mbedTLS submodule initialized and provide CMake and Ninja. Run `bash walklink/host_test.sh`. For movement checks run `c++ -std=c++17 esp32/test.cpp -o /tmp/walk-step-test && /tmp/walk-step-test`.

| Check | Result before release |
| --- | --- |
| Physical AIPI | App, team library, voice area and existing saves compared successfully. USB log ended after the bootloader selected OTA1. Owner opened My Team after reconnect. New speech bank and live transfer still need hardware checks. |
| Host | 51,705 attacker recommendations, eight practice exercises, 1,025 keyboard lookups, 153 Settings and guide configurations, 30,000 generated quiz cases and 50,000 randomized game ticks passed. These are not speech accuracy numbers. |
| Browser installer | Packaged scripts loaded under Node. Simulated factory install, eight earlier updates, portable trainer export, import and same-device undo, current-image detection, backup restoration, corruption and mismatch paths passed. |
| Watch | Public Artemis and ESP32-S3 reference builds compiled. Simulated transport tested retries, lost acknowledgements, duplicate prevention, counter wrap and device state recovery. |

Still needed: desktop browser checks on Windows, macOS and Linux with a spare compatible board, physical restore, rapid button trials, representative speaker accuracy, real watch round trip and measured battery impact. No battery-life or voice-accuracy guarantee.
