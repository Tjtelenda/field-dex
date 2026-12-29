# Port Field Walk to an ESP32 with a motion sensor

This is a source example, not a universal watch binary. It uses the same ESP-NOW packet format, pending-trip ledger and acknowledgement flow as the Artemis companion. The example uses a serial console instead of a screen. The radio needs exclusive Wi-Fi use on channel 1 during sync. Stop other Wi-Fi consumers first. No cloud, wireless credentials or phone are required.

## Add your sensor

In main, add a C++ file to the SRCS list in CMakeLists.txt. Implement **one** of the two weak hooks in example.cpp with your sensor driver. Initialize I²C or SPI and the correct pins for the board first. Return false on bus errors. With no driver the application refuses to start a transfer.

- `extern "C" bool boardCounter(uint16_t* value)` returns a cumulative hardware step count modulo 65536. Prefer this for low-power operation. Read the current total before a sensor reset and call FieldWalk::invalidate() after resetting the counter.
- `extern "C" bool boardGravity(float* x,float* y,float* z)` returns acceleration in g, including gravity. Feed fresh samples at about 25 Hz. The example estimates peaks from three-axis magnitude with hysteresis and a 260 ms refractory period. Wrist motion can produce false steps. Tune on a known walk and a stationary test. This software path does not count while the CPU is asleep.

Build from this folder using an activated ESP-IDF 5.x environment. The reference target was compiled for ESP32-S3 with `idf.py set-target esp32s3` then `idf.py build`. Use your board's own flash layout and serial configuration. Integrators must implement standby behavior, honor the screen-off preference, and checkpoint before sleep. This sample stays awake and needs a nonblocking console.

## Exercise the interface

Open Walk Sync on AIPI. On the serial console send **s** to start. Compare codes, then send **s** only after a match. Use **n** or **p** to move and **s** to select. Review the change on AIPI. **q** closes the link. For a screen or physical buttons, call tick regularly, read view(), and map press(-1), press(1), press(0) with the current millisecond time. Use the same task for sampling and UI.

Run `c++ -std=c++17 test.cpp -o /tmp/field-motion && /tmp/field-motion` on a host for synthetic movement and counter tests. Physical accuracy, board pin assignments, battery impact and live transfer are unverified.
