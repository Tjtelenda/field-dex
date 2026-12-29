# Field Walk for CircuitMess Artemis

Standalone companion build for the **4 MB ESP32-S3 CircuitMess Artemis** with LSM6DS3TR-C. It includes a dedicated Field Walk launcher and the activity view. It omits household services, home network settings, assistant permissions and private relay functionality. Installing on a customized watch replaces its current app and artwork. The AIPI works without a watch.

**Build status:** compiled against the local Artemis source tree. The standalone build has not been installed on a watch. The previous personal edition booted on Artemis. An outbound transfer was reported with an earlier personal build. Revised XP, return and swap were tested with simulated radios.

## Use it

Open Field Walk, press Select on the Field Walk counter, then Select to begin a sync. On AIPI open Walk Sync. Compare the six digits before confirming on both. Use the rocker to choose a companion or egg and Select to submit. Review and confirm the change on AIPI. Wait for both acknowledgements. See [Field Walk](../Field-Walk-Guide.md) for step modes, return and recovery.

## Images for experienced owners

The images folder contains the app at **0x10000**, matching SPIFFS artwork at **0x2f6000** and a **comparison-only** partition table for **0x8000**. Compare SHA256SUMS and use only a matching Artemis layout with a compatible bootloader and no encryption or secure boot. Keep a private full backup and confirm you can enter download mode before testing. The files are not a combined factory image. Do not write the table, bootloader, NVS or an AIPI image. A failed installation requires restoring the original matching app and artwork. Do not put backups in this repository.

## Rebuild

Start with [CircuitMess GC_Artemis-Firmware at e4608dc](https://github.com/CircuitMess/GC_Artemis-Firmware/tree/e4608dc043a48961adcbbc85a80d9075fb7491fc). Initialize its recursive submodules. Follow the upstream build instructions including its JPEGDEC, LovyanGFX and ESP-IDF patches. Use the upstream IDF revision 3a45d4e949a174e8829a2e4c86c421b030ceac5a in a dedicated checkout. Copy the **contents** of overlay over that checkout, including sdkconfig, main and spiffs_image. Run `idf.py build` from the project root in the activated IDF environment. A fresh checkout rebuild may differ in app metadata.

The separate watch-overlay folder at the root is a host simulation fixture. Use this directory's overlay for the actual watch.
