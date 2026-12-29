# Trainer saves and favorites

Home now has three pages. Tap L to move and R to open. The last page has My Team, Gym Help, Move Dex and Favorites. Hold both buttons to return Home.

## Keep a shortcut

* In a Dex entry, double-tap R, move from Find by name to Pin Pokémon and press R.
* On a guide page or a catch location, double-tap R and select Add to favorites. The shortcut remembers the game and page or spot.
* Inspect a companion in a habitat. Cycle to Favorite and press R. A pin follows that individual through evolution, PC storage and Field Walk.
* Open Favorites. Choose one of four shelves, then L to browse, R for Open or Remove. Double R backs up. Each shelf holds 32 pins.

![Four favorites shelves](docs/Dex-Pins.png)

## Move a trainer by USB

Use the matching offline installer on a computer with desktop Chrome or Edge. Use compatible team-library firmware on both AIPIs. This installer recognizes the Pocket Cart build for trainer management. It leaves the game, resume point and cartridge save alone. Let the Dex save and return your Field Walk traveler before changing devices. An older file can roll back progress, so use one active device at a time.

1. Connect the source by USB and choose **Export trainer**. Select the USB serial device. After verification, use **Save trainer** and choose a new local .fdxs file.
2. Connect the destination. Choose **Import trainer**, pick that .fdxs and then choose the destination board. An active trip blocks normal imports and exports.
3. Save a separate **.fdxu** undo file. Keep it for that destination only. Select **Replace trainer** to overwrite the destination's entire trainer save. Keep USB connected until verification finishes.
4. Check your trainer, party and collection. For an interrupted import, use **Undo import** on the same device with the .fdxu. It restores the entire previous save region including older snapshots.

The portable file has the current trainer name, collection, nickname data, preferences, progress, team sheets, favorites and trip history. It omits old journal generations, firmware, voice training and device settings outside the save region. It contains personal data. Keep files private, offline and unedited. Checksums detect damage. They do not authenticate files from strangers.

## Firmware recovery

Keep the .fdx created before an upgrade. This release writes a version 2 trainer sidecar on the next save. Returning to an earlier application requires its matching saves. Restore backup with that .fdx on the original device replaces the app, library region and saves as they were before upgrading. Progress since that backup is lost. Never use an older app-only recovery to downgrade a version 2 save.

The USB wizard is tested with simulated flash and real firmware-format synthetic saves. A host migration check runs the firmware reader on the exported bytes. The browser-to-board import and undo workflow still needs a spare device test.
