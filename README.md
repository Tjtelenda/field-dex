# Field Dex

**[Victory Road and Partner Station](Victory-Road.md)** · One user-supplied English Red, Blue or Yellow ROM on first install. Change games on your computer. Hold both buttons during play for the game overlay.

A pocket Pokémon reference, game collection and virtual habitat for the original AIPI Lite. Search by voice or with two buttons, look up a type matchup, and pick up an old save with a guide that remembers where you stopped. The Dex runs offline.

## In this build

Victory Road starts muted each time you launch or resume a game. Hold both buttons until the bar fills, release, then select ROM sound. Tap R to cycle through Off and levels 1–5. Tap both to return. Music and effects share that control. The Dex sound settings still apply. The audio fix was confirmed on Yellow. This build also adds Sleep and Fast text for fresh games.

[Team Builder and Move Dex](Team-Builder.md) · [Walking expeditions](Walking-Expeditions.md) · [Habitat guide](Habitat-Guide.md) · [Favorites and USB saves](Trainer-Saves.md)

Use the installer bundled with this build or run `cd wizard && python3 build.py` from the extracted source.  Keep the matching recovery file for downgrades.

![Team planner screens rendered by the host](docs/Dex-Team.png)

**[Download the installer](https://github.com/Tjtelenda/field-dex/releases/tag/v0.1.0-preview.6)** · [About the project](ABOUT.md) · [Button guide](AIPI-Buttons.md) · [Manual](MANUAL.md) · [Voice Lab](Voice-Lab.md)

![Simulated Dex search and offline voice enrollment](docs/Dex-tour.png)

[Cartridge delivery](Cartridge-Delivery.md) is a separate experimental desktop command. Reader tests are simulated.

## Install on AIPI Lite

1. Download **AIPI-Field-Dex-Installer.zip** from Releases and extract it. Open **Install.html** in current desktop Chrome or Edge with Web Serial and local file access.
2. Charge the device, close serial monitors, plug in a USB data cable and choose the USB JTAG/serial device. The installer checks for the supported original 16 MB AIPI Lite layout.
3. Read the detected operation and save the recovery file on a private local drive. A first installation **replaces Muse**. Keep that backup off GitHub.
4. Install, leave USB connected until verification finishes and check the display. On a fresh profile the professor introduces the controls, trainer setup, partner quiz and optional tour. An upgrade keeps existing saves.

**Preview release.** Yellow passed app readback and a boot smoke test on an AIPI Lite. The browser installer, party exports and switching were tested with simulated flash. No game ROM or personal save is bundled.

Double R on Home opens Sound, Volume, Info Tour, Sleep and Power Down. L advances and R selects. Double R closes. Cries Only skips music and both power cues. Power Down has a separate animation after a three-second hold and release. Voice Lab stays on Home and Legends stays in Trainer Park.

![Simulated Home Menu and shutdown frames](docs/AIPI-Quick.png)

## Interactive tour and Field Walk

Choose Info Tour on Home. At a practice prompt, L skips and R starts. Try typing HI and selecting Send, feeding a hungry resident, or playing a short round of each game. Send checks the letters locally. Practice does not change your progress.

![Simulated keyboard and game exercises](docs/Dex-Practice.png)

Put Artemis on the left and the Dex on the right. Open Field Walk on the watch and Walk Sync on the Dex. The traveller screen shows trip steps and projected level progress. The Dex settles time bonuses at sync. [Transfer, return and older trip instructions](Field-Walk-Guide.md).

![Simulated traveller at a level boundary, cap and on an older trip](docs/Walk-XP.png)

## Try it

Type Lab excludes legendary and mythical attackers from suggestions. You can still search for them and check their weaknesses. Suggestions use generation and type data. They do not guarantee a specific move or local catch location.

- Open **National Dex**, double-tap R and select **Find by name**. Type PIK and choose Find. L advances and R selects.
- Hold R on Home to speak. Select the correct generation for name recognition. **Voice Lab** learns three examples per name. It stores local patterns, not raw recordings.
- Open **Game Guide** for quick hints or the full walkthrough. Each has a separate bookmark. The guide covers 38 international titles in 22 shared walkthroughs.
- Choose **Trainer Park** for six games, habitats, egg care, evolution, contracts and five prestige milestones. Open **Info Tour** for contextual instructions.
- Hold both buttons for Home. During live action games, pause before using the options menu so fast taps still control the game.

## Optional companions

| Target | What ships | Evidence |
| --- | --- | --- |
| [Artemis](artemis/README.md) | Standalone watch firmware, matching artwork and overlay | Public build compiled. An earlier watch build booted on hardware. Outbound transfer reported on the earlier personal build. Revised round trip awaits hardware testing. |
| [Other ESP32 boards](esp32/README.md) | ESP-IDF example with step-counter and raw accelerometer hooks | ESP32-S3 compile and synthetic movement tests. Requires board-specific sensor wiring and calibration. |

The AIPI installer cannot flash either companion. [Field Walk procedure](Field-Walk-Guide.md)

## Build and test

For a firmware rebuild, activate ESP-IDF 5.2.1 and run `bash portable-build.sh`. For the offline browser package run `cd wizard && python3 build.py` from a clean checkout. This packages the pinned image in dist, not an arbitrary local build. See [engineering notes](docs/ENGINEERING.md) for tests, storage and release scope. The vendor directory includes required components and their license files. Older screenshots and gallery images may show earlier labels.

## Credits

Unofficial, noncommercial fan project. Pokémon and related names, art and audio belong to their respective owners. No affiliation or endorsement. This repository does not grant a blanket license to third-party material. See [SpriteCollab artists](SpriteCollab-Credits.txt), [SpriteCollab terms](SpriteCollab-License.md), [Dex artwork](Dex-Fronts.csv), [runner credits](Runner-Credits.csv), [eggs](Egg-Credits.md), [guide sources](Guide-Sources.md) and [browser dependencies](wizard/LICENSES.txt).
