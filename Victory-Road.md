# Victory Road

Install one English 1 MiB Red, Blue or Yellow .gb file you provide. The desktop manager verifies its SHA-256, compresses it, verifies the decompressed bytes, then pairs the cartridge with the precompiled firmware locally. No source compiler or upload is involved. Check the accepted revisions in [cartridges.mjs](wizard/cartridges.mjs). Modified games and other languages won't pass.

## On the AIPI

Tap both together to leave the Victory Road picker or Partner Station. In the Game Boy button picker, tap both to resume. During play a short tap of both buttons sends B. Hold both for 850 ms until the bar changes color, then release to open the Dex menu.

Home starts with National Dex, Victory Road, Trainer Park and Favorites. Pick Victory Road to play the installed game. The desktop manager handles game changes.

| Gesture | While playing |
| --- | --- |
| Tap L | Turn the direction indicator |
| Hold R | Walk in that direction |
| Tap R | A |
| Tap both | B |
| Hold L | Choose a Game Boy button. Use L to reach Start and R to send it |
| Hold both, release when the bar fills | Continue, What's Next, Team Dex, ROM sound, Sleep, Victory Road or Save and Quit |

## Sound and Sleep

Victory Road starts muted each time you launch or resume a game. Hold both buttons until the bar fills, release, then select ROM sound. Tap R to cycle through Off and levels 1–5. Tap both to return. Music and effects share that control. The Dex sound settings still apply.

Sleep writes and verifies a resume snapshot before deep sleep. Tap L to wake. If a cold boot opens Home, use Victory Road → Resume. Keep using Start → Save for durable game progress. New games on blank storage start with Fast text. Existing save preferences stay yours.

The audio fix was confirmed on an AIPI Lite running Yellow. Sleep duration, wake behavior and battery draw still need physical testing.

Start → Save records game progress. Save and Quit captures quick resume. Use the game's own Save before switching, exporting or visiting Partner Station. What's Next uses the last valid game save. Map, badges and key items suggest a chapter. A detour or an unfinished conversation can fool it. Tap both to return to play.

Info Tour → Victory Road offers a disposable practice room. Walk and open Start. Practice uses separate memory. Your existing trainer can try it without a reset.

![Professor lesson](docs/Oak-Lesson.png)

## Partner Station

![Partner Station](docs/Partner-Station.png)

From Victory Road, cycle to Partner Station. Visitors leave the party while they train in the Safari Zone or walk on Artemis. Keep one healthy partner. Return guests to their original trainer for free. Eligible native Kanto residents can join permanently for 4, 8 or 12 stamps based on the game's owned, seen or new status. The receiving team's levels and badges limit incoming levels. Win games in Trainer Park for stamps and bag supplies. Confirming an edit clears quick resume. Save first.

## Change games on a computer

1. Save in the game, return travelers and bring visiting partners back. Charge the device and connect USB.
2. Open the extracted Install.html in desktop Chrome or Edge. Use **Back up game** to keep a private .fdxgame for the current edition on this device.
3. Select one .gb and, if needed, the matching .fdxgame. Choose **Change game / restore game save**. To restore the current game only, select just its backup.
4. Yellow has dedicated save space. Red and Blue share a pair of banks. The manager requires a verified outgoing save before replacing occupied banks. Keep the latest file for each edition. A Partner Station transaction mismatch blocks restoration.
5. Save the full .fdx recovery file and confirm the operation. Keep the device connected until verified. On interruption, reopen Restore backup with that same device and file. Full recovery rolls back newer progress and can contain a private cartridge and personal data. Do not share it.

## Move one party member out

Use a supported in-game save. For a Safari Zone resident, first join the game through Partner Station and check the resulting party. Select a party slot in the manager and choose **Move Pokémon out**. Check the species number, level and position. Save the required recovery file. Confirm and choose a new empty .pk1 file. The manager removes the member from the saved party, rebuilds checksums, clears quick resume, verifies the flash and then writes the file. If export fails after removal, restore the verified recovery file. The last healthy member cannot leave.

This is one-way. There is no Pokémon import button. The file includes original trainer data and is a copyable file. Restoring an older backup can undo the removal. Team planner entries are reference data. This does not write to a retail cartridge, transmit to a console, certify legality or guarantee acceptance by other software.

The separate [desktop cartridge companion](Cartridge-Delivery.md) can prepare and write a save with an additional party member through FlashGBX. Tested with a simulated reader only.

## Build and tests

The emulator uses [Peanut-GB by Mahyar Koshkouei](https://github.com/deltabeard/Peanut-GB/tree/d0bcca771c83a2638c93a9ae61f3d51f226dc905) with local sprite fixes and [MiniGB APU](main/apu/LICENSE) by Alex Baines and Mahyar Koshkouei. See [core notices](main/peanut_gb.h) including the SameBoy attribution.

Run `cd wizard && node verify-games.mjs` with Node 24. Optionally append private .gb paths to exercise packing and switching. From the repository root, `cc -O2 serial_probe.c -o /tmp/dexprobe && /tmp/dexprobe` checks only two synchronized host cores. No wireless trading or battling ships in this preview.
