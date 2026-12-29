# Telenda Labs · Field Dex for AIPI Lite

**[Victory Road and Partner Station](Victory-Road.md)** · One user-supplied English Red, Blue or Yellow ROM on first install. Change games on your computer. Hold both buttons during play for the game overlay.

**Double R for options.** From a Dex entry this opens the menu on Find by name. On Home it opens shortcuts and audio controls. In the guide reader, Trainer Card overview, Settings, Voice Lab menu or Trainer Park, choose instructions or a local action. Double R again closes options. Pause first in active Skyline Run, Tide Line, Safari and Type Blitz so rapid gameplay taps remain immediate. The keyboard, walkthrough, picker screens, recording, transfers and confirmation dialogs keep their displayed controls.

## Navigation edition

Use the separate installer ZIP for a supported device. Read wizard/START-HERE.txt first. To rebuild that installer from this source archive, run python3 build.py inside wizard. It uses the checked prebuilt image in dist. It does not install anything by itself. Some gallery pictures illustrate earlier screens. The current button card takes precedence.

[Voice Lab guide](Voice-Lab.md)

**Search by name.** Open National Dex and tap R twice. Choose Find by name with R. Use L to highlight a row, R to enter, L to move and R to type. Try PIK, then select FIND. L cycles through matching entries and R opens one. Double R in results to edit the query. Use DEL to correct a letter. EXIT returns to the Dex menu. You can skip spaces and punctuation.

**Info Tour.** After the first partner reveal, the professor offers Info Tour. Choose L to skip or R to tour. The offer returns after Erase and reset. To replay anytime, choose Info Tour on the first Home screen. Highlight an app with L and press R to learn. Read at your own pace. R advances and L goes back. Finish the Trainer Park introduction to browse individual games. Double R backs out one layer. Hold both buttons to leave. Choose Try It after a lesson. L skips and R starts. Type HI on the regular keyboard and choose Send to check it locally. Trainer Park offers one practice exercise for each game and a feeding exercise. Use L to skip timed drills or double R to leave the keyboard and choice drills. After success, L repeats and R continues. Practice never changes your profile, inventory or scores.

**Home Menu.** Double R on Home for Sound, Volume, Info Tour, Sleep and Power Down. Tap R to open or change, double R to return. In Home, Home Menu, Settings, the Dex menu, title and guide lists, Legends and Voice Lab lists, tap L once per item or hold L to scroll. In Settings and guide contents, holding stops at the last item. Tap once more to wrap. Power remains in Settings and on long L outside scrolling lists. In Trainer Park menus, hold either button 1.1 seconds for Back. Gameplay retains its timing controls.

**Voice Lab.** Start with the current Dex entry, browse, enter a number, or follow Guided training. Check the sprite, hold R until the meter appears, say the name and release. Repeat for three accepted takes, then R to save. The offline matcher uses the current generation. Erase and reset also deletes trained names.



[All 24 guests and their habitats](Legendary-Journal.md) · [Start the campaign](Star-Keeper.md) · [Game ranks](League-Guide.md) · [Habitat items](Habitat-Decor.md) · [Controls](AIPI-Buttons.html)

**First start** on a compatible device with empty game storage opens the professor introduction after the logo. Tap R through the four introduction panels. L changes trainer and R confirms. Enter your name, answer the ten branching questions and meet your first partner. On an existing profile the device resumes your save. This archive contains no player save. Settings → Erase and reset starts over and deletes all local game progress.

This is an app and data package for the exact prepared layout below. It does not provision an arbitrary factory device. Assets needed at runtime are compiled under main or supplied under dist. No watch is required. The watch overlay is for reference against a compatible Artemis source tree. It is not a separate flashable watch image.



This build is for the original AIPI Lite, ESP32-S3, 16 MB quad flash, 8 MB octal PSRAM, ES8311 and 128 × 128 display. This is a standalone offline app. Wi-Fi, a server and a host computer are not required during use. The 1,025 entries and short clips come from the existing Watcher archive. Use this package privately. Third-party firmware component licenses are included.

## Full-body entry artwork

All 1,025 static entry images use one PokeAPI front sprite set, listed in Dex-Fronts.csv. Each 96 × 96 canvas is sampled to 80 × 80 before trimming. Lowest visible pixel at row 96. The gold gauge uses the Dex measurement and the cyan reference represents 1.8 m. Sprite proportions are illustrative. Use privately, noncommercially. Trainer Park uses the separate SpriteCollab pack. See SpriteCollab-Credits.txt and SpriteCollab-License.md for attribution and noncommercial terms.

## Field Research

First use and Erase and reset open the professor introduction, trainer selection, name entry and ten-question partner quiz. Returning profiles open the Field Dex index. Use Settings → Trainer profile → Partner quiz on a migrated profile to add a starter without erasing progress. See [the button card](AIPI-Buttons.html) for Hatch Lab, keyboard and power controls. Left moves and right opens. Press left once and right once for Trainer Park. Triple right on a Dex entry also highlights Trainer Park. Press right to open it. Visit [the field guide](AIPI-Research-Guide.md) for the complete campaign. **Travel bonus.** While assigned, a traveller earns 1 XP per 40 full minutes tracked by the AIPI, plus 1 per 100 eligible steps on sync. Home shows pending time XP. An eight-hour trip with 6,000 steps earns 72 XP before the level cap. The timer uses powered time, including AIPI light sleep and the habitat tour. It cannot see whether you are wearing the watch. It stops on return, swap or local recall. Recall keeps completed time XP but forfeits unsynced steps. The timer saturates after 65,535 minutes per trip. Raised companions stay capped. A travelling incubated egg gets one extra heat unit per minute, 4 instead of 3, or 5 instead of 4 after Prestige 2. Bring it home to hatch.

**Home companion.** A traveller on the watch takes priority and shows the last synced step total for that individual. Otherwise your active partner shows bond normalized to 100, or the active egg shows its hatch progress. Watch status requires a synced trip. The Trainer Card tracks Study for species with one or more gameplay study marks and Full for species with all three. Opening a Dex entry alone gives no marks.

## Startup and shutdown

The TL ball reveal plays the supplied nine-note score at 150 BPM over 1.895 seconds. The 630 ms sign-off plays four falling notes and a 146.83 to 55 Hz glide after a 50 ms pause. A 50% square wave uses a 5 ms attack. The 10 ms releases fit inside note lengths, with extended fades on the final notes. Hold the right button through the first logo to silence startup. The saved mute setting applies to both cues. The two cues use the current volume up to 32. Sleep, wake and cancelling a power hold do not play a cue. Shutdown starts only after the full confirmation hold and release. The last frame is black. The editable score and renderer are in main/signature.h.

## Controls

1. The right function button operates the guide. Press and hold for about a third of a second. Wait for LISTENING, say a name such as “Pikachu” and release. A short silent tail lets the recognizer finish. A hold is limited to about five seconds. No speech is stored on disk. No wake word or internet service is in use.
2. Generation one loads at boot. To look up Lucario, hold and say “generation four”, release, wait for the list to load, then hold and say “Lucario”. Each generation has a separate speech list. The current generation appears above the art. Correct names are not guaranteed, especially invented spellings.
3. Say “play cry”, “show stats”, “show profile”, “show family”, “show weakness” or “show entry”. The Dex plays a short excerpt on request. Habitat interactions and games can also trigger cries. “Quiet mode”, “sound on”, “volume up” and “volume down” change playback. The base type chart excludes abilities, alternate forms and battle effects.
4. Left advances one entry. Right turns the page. Double R opens the Dex menu at Find by name. L advances and R selects. Choose Previous entry to go back one species. Hold both buttons to return Home.
5. “Number search” opens the four-digit index. Say each digit in its own hold, including leading zeros. For 0025 say “zero”, “zero”, “two” and “five”. Or say “two”, “five” and “look up”. Manual mode uses left to increment the current digit and right to accept. Triple tap cancels. Invalid numbers reset the field.
6. “Next generation”, “previous generation”, “first entry”, “surprise me”, “help” and “back” also work as commands. The full generated English phrase list is in commands.csv. Rows list bank, local ID, spoken phrase and action. IDs 1–1025 are species. Global actions begin at 1100 and repeat in each bank. There is no general-purpose language model.
7. Hold and ask “What is good against Pikachu?” in the Pokémon’s generation. The screen shows attack types and damage multipliers. If a long phrase misses, say the name, then “show weakness” on a separate hold. Manual fallback is the fourth Next page after Entry.
8. Say “type mode” or triple tap, move to Type mode with left and select with right. Wait for TYPE LAB. In one hold say “what is good against fire” or “what is good against rock normal”. Say the two types together in either order without “and” or “slash”. Hold again to ask another question. Tap once to return to names. Bank 10 has 324 type questions and three exit phrases. The nine name banks and Type Lab load separately to fit the 400-phrase engine.
9. The answer is visual. Rock/Normal takes 4× Fighting damage. Legendary and mythical attackers are excluded. The suggestion prioritizes the largest multiplier, then a Pokémon in the current generation, then its higher base Attack or Special Attack. Use a move of the listed type. This uses base typing only. It does not check moves learned, defenses, abilities, alternate forms or the player’s team.
10. During a close speech match, tap left to move, right to choose or triple right to cancel. Hold right to record another phrase.
11. On an active USB host the default is a habitat panorama after 60 seconds. Off-host the display sleeps after 30 seconds by default, or 15 seconds at a known battery estimate of 15% or lower. A wall adapter may appear off-host. From a dark screen either key wakes. On the panorama L returns and R visits the more visible habitat. Open Settings to adjust timeout, display policy or sound, sleep now or power down. For Power off, hold either key three seconds and release when full. Hold left about three seconds to turn on. USB power may keep the board in deep sleep. Physical latch and charging behavior require confirmation.
**Game Guide.** From Home tap L twice, then R. Pick your title. L moves, holding L scrolls and R chooses. The selector opens on Currently playing if supported. Choosing a title also updates your game preference.

**Quick help.** At WHAT DID YOU DO, pick the last area or milestone you finished. The next section opens. If you are stuck inside an area, choose Whole Guide and open that area instead. Just Started goes to the beginning. Resume Quick returns to your previous quick page.

**Whole Guide.** Pick a chapter from Contents or choose Resume Full. L goes back one page and R advances through the whole book. Double R opens options. Choose Chapter list to return to the index. Hold both buttons for 1.1 seconds and release to save and return Home. Each game has separate quick and full bookmarks. A page left open for 15 seconds also saves. A sudden loss of power before a save may lose recent page changes.

**Scope.** The reader has 723 milestones across 22 walkthroughs for 38 international mainline titles. Related versions share routes. Suggested levels are preparation targets. Some postgame and optional finds are included. There are no separate DLC, spin-off or Japan-only walkthroughs. The older spoken milestone shortcuts still give short hints and do not move these two bookmarks. The guide cannot read a game cartridge.
13. Try “Pokémon Emerald”, “Pokémon Emerald I beat Mauville City Gym”, “Pokémon Emerald I beat Wattson” or “Pokémon Emerald I beat Falbor City Gym”. Fallarbor is a town without a Gym. Go west on Route 114 to Meteor Falls. These are short suggestions keyed to a milestone, without game save access. Version and phrase coverage is in guide-commands.csv. Guides cover main routes from Kanto through Paldea including Legends Arceus. Some titles share routes. Open-world games use a suggested order. Legends Z-A has a dedicated button-operated guide.
14. Say “where to catch” after choosing a game and entry. Locations are condensed by place and method. Pokémon forms, floors, encounter rates, time, weather and unlock conditions are not modeled. Special gifts and events may no longer be available. NO RECORD means no matching record, and NO DATA FOR GAME means no coverage. Neither proves unavailability. The source has partial encounter data through Sword and Shield with their expansions. Later games including Brilliant Diamond, Shining Pearl, Legends Arceus, Scarlet, Violet and Legends Z-A have no location data here.
15. ESP-SR is backed by a local spectral template matcher. It uses the current bank plus guide phrases. Templates are computed from synthetic English speech and can be sensitive to accents, timing, background noise and similar names. The boot check tests the combined recognizer with synthetic speech. The microphone and speaker require separate physical checks. Short clips for #0963 and #0964 are identical in the original archive.

Sources include [PokéAPI public CSV data](https://github.com/PokeAPI/pokeapi/tree/master/data/v2/csv) and the original Watcher archive. The shipped atlas and feature tables are already compiled into the app. No downloads during device use.

## Device and build boundary

The active partition table is at 0x10000. Ignore the obsolete table at 0x8000. This layout replaces the original app with the art pack. OTA1 is the only bootable app. Do not run generic idf.py flash, erase-flash, the generated flash_args or any old updater that selects the original slot.

| Region | Location | Purpose |
|---|---|---|
| OTA0 | 0x020000–0x41FFFF | Trainer Park art pack, 1,962,835 bytes at the start. Voice Lab at 0x220000 through 0x376FFF. Team library at 0x377000. Keep OTA0 inactive |
| OTA1 | 0x420000–0x81FFFF | Active Field Dex, 4 MiB |
| Field archive | 0x830000–0xC2FFFF | Includes colony snapshots at 0xBB0000 and the save journal at 0xC20000 |
| MultiNet | 0xD00000–0xFFFFFF | Speech model |
| OTA selection | 0x1D000–0x1EFFF | Preserve both sectors. Keep OTA1 active |

Keep the previous app and matching 0x80000-byte save image from 0xBB0000 together. This release uses eleven rotating colony blocks plus three for names, trainer and eggs. After saving on this version, rollback requires the matching save image with the earlier app. Erase and reset is destructive to game data and starts onboarding again.

The app maps and checks the art pack at startup. A generic OTA operation may overwrite it. Personal voice storage occupies 0x220000–0x376FFF. Do not overwrite the graphics slot when updating. The original bootloader, identity, pairing and settings were left intact. No new copy of Muse was made. Recovery to Muse requires the owner’s external copy and a verified restoration of its app before selecting it.

## Local checks and rebuilding

The release includes an ESP-IDF 5.2.1 build script and the existing prepared data. Never use generic flash commands with this layout. Preserve OTA1 and the save areas. The app and graphics pack must match. This package deliberately contains no automatic installer.

```sh
(cd dist && shasum -a 256 -c SHA256SUMS)
bash portable-build.sh
bash test.sh
```

Host tests use synthetic input. Verify speech, buttons, sound, battery and walking on the hardware separately.

## Trainer art

The user-supplied FireRed / LeafGreen Player Sprites sheet is the source of Red and Leaf trainer sprites for the card and activities. Keep this personal build private. This art is separate from the SpriteCollab assets. The source sheet digest is recorded in main/red_frames.inc. The original PNG is not bundled. The app builds from the compiled sprites. To regenerate them locally, run import_trainer.py with the original PNG path in a Python environment with Pillow.

The separate user-supplied opening sheet provides Professor Oak, the two full-body character choices, the shadow and the dialogue artwork. The compiled frames are in main/lecture_frames.inc. Before distributing a build, verify redistribution rights for each artwork and audio source. Noncommercial SpriteCollab permission applies to its own contributions. A clean game profile does not grant redistribution rights.

## Local playback and guides

- **On** plays music during habitat visits and the idle tour, with softer backing during cries. **Cries Only** skips music and both power cues. **Off** silences the speaker. Voice input works in every mode.

The user supplied the National Park MP3. main/owner_track.inc embeds a 106.071-second loop with a one-second crossfade. park_convert.py takes the matching 16 kHz mono signed 16-bit WAV as input under Python 3.9 with audioop. The original MP3 is not required for playback. Use python3 make_books.py to regenerate the walkthrough tables. Source indexes are in Guide-Sources.md. Each profile stores bookmarks in a 216-byte checked extension after the egg records.

## Sending a partner

Place Artemis on the left and the AIPI on the right. After the devices confirm the save, the ball travels across the two displays and opens at the receiving end. The animation is timed locally, so radio and display timing can shift the crossing slightly. A swap returns the previous traveller before sending the new one. An egg stays an egg. Finish hatching in Hatch Lab.

A failed save, offline recall or recovered transaction does not play a new transfer. If the final confirmation goes missing, check both devices and reconnect to reconcile the saved state. The AIPI waits for the watch acknowledgement. Crashes or lost packets can leave one device showing a different screen. The animation never changes step credit.

The watch uses an indexed-color sprite and keeps the shiny star visible because some color variants look similar. The artwork is stored on each device. No sprite files are sent over the air. Artemis passed app digest verification and eight status checks over 40 seconds. Radio sync and on-wrist step credit still need testing.

The original egg poses and crack effects are credited in Egg-Credits.md. The ball is adapted from the supplied opening sheet. Artemis integration files in watch-overlay are source additions for the matching watch tree. They are not a standalone watch distribution.

**Travel bonus.** While assigned, a traveller earns 1 XP per 40 full minutes tracked by the AIPI, plus 1 per 100 eligible steps on sync. Home shows pending time XP. An eight-hour trip with 6,000 steps earns 72 XP before the level cap. The timer uses powered time, including AIPI light sleep and the habitat tour. It cannot see whether you are wearing the watch. It stops on return, swap or local recall. Recall keeps completed time XP but forfeits unsynced steps. The timer saturates after 65,535 minutes per trip. Raised companions stay capped. A travelling incubated egg gets one extra heat unit per minute, 4 instead of 3, or 5 instead of 4 after Prestige 2. Bring it home to hatch.

**Home companion.** Home stays steady. A watch trip takes priority and shows pending trip XP or egg progress. Next comes a hatch-ready egg, then your selected partner with level and XP to the next level, then a warming egg. An empty team and tray show your raised count and trainer rank. The lab normally replaces the last egg automatically. Study and Full on the Trainer Card track one or all three study marks per species. Reading a Dex entry alone earns none.

**Trainer Park.** Safari Zone opens first. Tap L for the next station or hold L for about half a second and release to skip to the next section. Care → Outdoors → Quizzes → Progress → Home. R opens a station. Holding either button for 1.1 seconds goes back. On the idle tour L wakes the previous screen and R visits the most visible habitat.

**Companion XP.** From Care choose Inspect, or open Trainer Card → Team Record and press R with a partner. L turns pages through goals and each possible evolution. R returns. Inspect never spends coins. Choose Evolution from Care to confirm a form.

- **Rewards.** Games earn partner XP. Refill a need depleted by at least a quarter for 6 XP. Games and qualifying care get 1 extra XP at 96 bond or 2 at 160. Each hourly growth milestone earns 1 XP if every need is at least half full. A returned watch trip credits 1 XP per 100-step threshold crossed. Hardware sync requires matching watch firmware.
- **Evolution.** Each form needs at least 30 growth minutes, 25 or more in each need and space in the destination habitat. The local minimum is level 5, with higher species levels and additional conditions shown separately. Prestige 1 opens the permanent Stone Case. Other items cost the displayed coins on confirmation. A walking requirement can also be met with 10 games.
- **Raising.** A final form at level 30 or higher earns the permanent raised star and stops earning individual XP. Other forms can reach level 100 while awaiting evolution. Trainer XP is separate.

**League.** Each of Professor, Field Detective and Type Blitz has its own five tiers. L moves around the briefing. R starts ten-question Practice. The first action changes to Exam when the practice quota is met. Practice remains available. Wrong attempts count for study, timeouts do not. Choose Level for progress and Exam info for the entry requirement. Every exam has to be passed in a single sitting. You may pause. Returning to Camp, going Home or powering down ends the attempt. In a paused game or during quiz feedback both idle tour buttons return to the game.

- **Scout** needs 30 practice answers, then 11/15 on the exam.
- **Ranger** needs 60 practice answers, then 19/25.
- **Ace** needs 100 practice answers, then 32/40.
- **Master** needs 150 practice answers, then 54/60.
- **Mixed** needs 200 practice answers, then 85/100.
- **Skyline Run** needs 3, 5, 8 and 12 successful runs at 60, 120, 180 and 300 seconds respectively. Each path stays endless.
- **Tide Line** has eight piers and Great Lake. Progress requires distinct species and local catches. At the briefing choose Records for longest and heaviest catches by species and type.
- **Safari Trails** needs 8, 16, 28 and 45 successful shots respectively. Level controls the challenge and Area changes the scenery and species.

**Contracts.** Six tracks have eight jobs apiece. Finish the matching job in all six games for each badge. Trainer Card → Field Skills → R for Badges, then L for Hall of Fame. After Crown, go to Contracts → badge page → Prestige. L cancels. R restarts contracts and study totals with new exams, keeping your roster, records, badges and unlocked tiers. Prestige 1 unlocks the Stone Case and 2 unlocks the 4× incubator. Each prestige awards 3 uses up to 9, with 50 coins for each excess use.


## Reproducing the campaign checks

From the unzipped FieldDex directory, run `bash verify-campaign.sh` with Clang and its address and undefined-behavior sanitizers. The script runs local test doubles and creates scratch files. An activated ESP-IDF shell with CMake and Ninja also runs the two-device link simulation. No firmware write is performed. The included artwork and embedded recording are runtime assets. The separate unprocessed source sheets, recordings, device backups, pairing data and personal voice test samples are excluded.

The game-side tests exercise the five prestige milestones, 30 rank claims, invitation gates, the Star Journal, persistence, and new-player setup. Tests accelerate progression by injecting results and advancing clocks. Real button feel, audio balance, battery runtime, wireless performance and player pacing require hardware playtesting.
