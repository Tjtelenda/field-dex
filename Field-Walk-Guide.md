# Field Walk · optional watch companion

Use compatible firmware on both devices. A user confirmed an outbound transfer on the previous firmware. The revised visuals, XP and return need a physical check. No phone, account, hotspot or Bluetooth pairing menu is needed.

1. Open Walk Sync on the second page of the AIPI home index. Alternatively choose Train on watch in a resident’s Care menu to highlight that resident first.
2. On the updated Artemis, open Instruments → Field Walk → Select to open → Select to sync. Bring the devices together during the 45-second radio window.
3. Check the six digits on both devices. Cancel on mismatch. Press AIPI R and watch Select for a match. Rock to choose a resident or the active incubated egg and press Select.
4. Review the AIPI destination and step credit, then R to save or L to cancel. Wait for acknowledgement on both devices. Retry both on timeout.
5. Sync the same travelling partner to bank steps and bring it home, or choose another to swap. The traveller disappears from play and keeps its home slot. Starting a new trip excludes steps recorded while home. A confirmed return clears the traveller display and restores ordinary watch operation. An offline recall cannot notify the watch until you sync again.
6. Without the watch, Recall then Confirm on the AIPI returns a traveller and forfeits unsynced steps. Hold Home is suppressed during a transfer.

## Traveller screen

The moving sprite, trip steps and bar appear when you open Field Walk with a traveller. Select starts return or swap. Match both codes, then choose the same traveller to return or a new one to swap. AIPI R confirms the transfer.

The level bar projects step XP from the departure level, XP within that level and any steps left over from earlier trips. The Dex adds its own time bonus during settlement. TRIP shows progress in 100-step blocks for older trips. To refresh an older trip without ending it, start sync and match both codes. When the correct traveller appears in the watch list, use Back on Artemis and cancel on AIPI before submitting a choice. Reopen Field Walk. Eggs have a step bar rather than levels.

## Step counting on Artemis

After the arrival animation, rock to choose **Screen Off Too** or **Awake Only**, then press Select to save. The first is the default. For a current traveller, open Instruments → Field Walk and rock to edit. Pressing Select on the traveller screen instead starts sync.

- **Screen Off Too** uses the motion sensor during ordinary screen-off sleep. The watch reads the accumulated steps on wake. It never needs to leave the display or radio on.
- **Awake Only** pauses the hardware pedometer in standby, including the general Activity count. Awake steps count as usual. Neither option changes the screen timer or wrist wake preference.
- A saved choice survives a restart. A full shutdown saves trip progress but cannot record motion. A new arrival or swap offers the choice again. An acknowledged return stops assigning XP or heat and ends the trip override.

## Sending a partner

Place Artemis on the left and the AIPI on the right. After the devices confirm the save, the ball travels across the two displays and opens at the receiving end. The animation is timed locally, so radio and display timing can shift the crossing slightly. A swap returns the previous traveller before sending the new one. An egg stays an egg. Finish hatching in Hatch Lab.

A failed save, offline recall or recovered transaction does not play a new transfer. If the final confirmation goes missing, check both devices and reconnect to reconcile the saved state. The AIPI waits for the watch acknowledgement. Crashes or lost packets can leave one device showing a different screen. The animation never changes step credit.

The watch uses an indexed-color sprite and keeps the shiny star visible because some color variants look similar. The artwork is stored on each device. No sprite files are sent over the air. Artemis passed app digest verification and eight status checks over 40 seconds. Radio sync and on-wrist step credit still need testing.

**Travel bonus.** While assigned, a traveller earns 1 XP per 40 full minutes tracked by the AIPI, plus 1 per 100 eligible steps on sync. Home shows pending time XP. An eight-hour trip with 6,000 steps earns 72 XP before the level cap. The timer uses powered time, including AIPI light sleep and the habitat tour. It cannot see whether you are wearing the watch. It stops on return, swap or local recall. Recall keeps completed time XP but forfeits unsynced steps. The timer saturates after 65,535 minutes per trip. Raised companions stay capped. A travelling incubated egg gets one extra heat unit per minute, 4 instead of 3, or 5 instead of 4 after Prestige 2. Bring it home to hatch.

## Walking an egg

In Trainer Park → Hatch Lab, choose an unfinished egg, select Equip Incubator and press R to spend one use. Choose Walk Sync from the active egg to request the transfer. Each 100 credited steps adds one minute of heat, up to a third of the egg’s original heat requirement. Return the travelling egg before choosing another or hatching. Without a watch, passive heat and fruit still work.

## What runs

The Activity counter uses the LSM6DS3TR-C hardware pedometer, enabled through the installed ST register driver. ST AN5130 documents ±2 g default pedometer scaling independently of XL range. The existing 104 Hz accelerometer, wrist wake and gyro-off standby configuration is preserved. The console samples the 16-bit counter once each second while awake. No pedometer interrupt or new periodic sleep wake is installed. The firmware drains it on both sides of screen-off sleep and before IMU reinitialization. This handles a 16-bit rollover when fewer than 65,536 steps pass between reads. Longer gaps can undercount. A reset or implausible discontinuity establishes a new baseline. The activity history assigns a sleep delta to the bar at wake, so the individual five-minute buckets during sleep are approximate. Activity totals are for the current boot. Field Walk partner totals persist separately.

Watch NVS namespace fieldwalk / key trip1 contains owner and trip ID, species or egg label, shiny flag, cumulative trip counter, credited watermark and pending change. No keys or phone state are recorded. Save every 128 new observed steps, before offering a transfer, after its acknowledgement, and at controlled shutdown. Sudden loss of power can lose the unsaved remainder plus any yet-unread hardware counter. No step ledger write occurs with no active partner except when submitting a first assignment. AIPI uses its existing journal for binding, trip and credits. The encrypted transaction transfers one roster entry per request, its display name, species, egg and shiny flags, individual ID, trip number and totals. No location, raw accelerometer history, Wi-Fi profile or Home Assistant information is included.

ESP-NOW uses station mode on channel 1 for a 45-second foreground window. AIPI may linger up to five seconds after save while waiting for the watch. No access point, router association, BLE pairing or background scan. Home Deck's idle radio lease is released before starting. The iPhone BLE connection is not changed in code, but actual radio coexistence needs testing. P-256 ephemeral public points and device radio addresses are visible during discovery. The user compares a short code derived from the shared secret and both points, first on AIPI then watch. Application messages use mbedTLS AES-GCM, monotonic per-direction sequence numbers and fresh in-memory session keys. The displayed match is required on every connection. Handshake and PHY initialization failure paths close radio ownership. A small receive queue is retained across sessions. The AIPI build disables Wi-Fi NVS and PHY calibration storage. Existing Artemis BLE/PHY configuration remains in force. The session introduces no long-lived radio credential.

## Test checklist

With ESP-IDF activated, run bash walklink/host_test.sh in the extracted package. The test builds local mbedTLS from the installed watch SDK, executes the actual UI handlers and messages with mock drivers, and renders the actual two display buffers. Covered cases include counter rollover, IMU reset, simulated radio startup failure, expiry, current-partner preference, new assignment, owner switch, interrupted acknowledgement plus watch reboot, journal failure, same-session replay and invalid destination. It does not measure current or prove RF, I²C, flash reliability or phone coexistence.

1. Leave the watch still for five minutes with the screen off. Observe the Activity delta. On USB-powered wake look for TL PEDO ok=1 standby_ms=… delta=… in existing console output. No individual ID is printed. USB power here means the battery service is not reporting Unplugged.
2. Compare three walks of 100 manually counted paces while awake and asleep, with raise-to-wake on and off. Include desk typing and a short car ride as false-positive controls. An initial target is within 10% on sustained walks, at most two false steps in a five-minute stationary test. Check responsiveness and notification delivery during the transaction.
3. Complete one return, retain the partner, sync twice to check zero duplicate credit. Then switch to another, disconnect immediately after the AIPI save, and verify the next sync recovers exactly once. Check the 45-second timeout, Back and startup failure and reopen Home Deck afterward.
4. Measure old and candidate builds under the same battery charge, display, room, motion, phone and notification conditions. Record at least two equal overnight sleep runs per build. Separately compare current and elapsed time for one sync and idle after timeout, using an inline battery meter if available. USB charging current is not a battery-life measurement. Verify radio current drops after success, cancel and timeout. Check BLE reconnection and repeated short launches for memory pressure. No endurance result has been measured yet.

Source for hardware behavior: https://www.st.com/resource/en/application_note/dm00472670-lsm6ds3trc-alwayson-3d-accelerometer-and-3d-gyroscope-stmicroelectronics.pdf#page=52
