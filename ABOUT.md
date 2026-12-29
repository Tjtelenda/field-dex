# Field Dex

**Embedded C · ESP-IDF · ESP32-S3 · Offline speech recognition · Web Serial**

I restored a Game Boy Advance SP and started playing FireRed again. Then I put it down for a few days. When I picked it up I had a party of six and absolutely no idea why I was standing in that town.

I had a few ESP32 devices lying around. I figured I could turn one into a Pokédex that remembered where I left off. I also know myself. I love a gadget, but if all it does is answer the occasional question, it’s going in a drawer.

## What fits on two buttons?

The AIPI Lite has a 128 × 128 screen, two buttons and 16 MB of flash. L moves and R chooses. I used that same idea for a keyboard, a guide with bookmarks and a practice room where you can learn the controls without touching your save.

I wanted to look up a Pokémon by saying its name. Getting a confident wrong answer was worse than having to type. I added a shortlist for close matches and a Voice Lab where you can teach the device how you pronounce a name. It keeps patterns locally and discards the recording.

## Why I keep picking it up

I spent time researching progression and what makes a short game worth coming back to. The Safari Zone became the place where those decisions meet. A partner you hatch can go fishing with you, react to its neighbors, earn XP or leave for a walk on an Artemis watch. Contracts give a five-minute session a purpose. Longer goals unlock new fishing locations, tougher challenges and legendary visitors.

## Getting back into the game

Victory Road runs a game you supply through Peanut-GB, with audio from MiniGB APU. I added a reader for English Red, Blue and Yellow saves. It checks the map, badges and key items to suggest the next guide chapter. That’s the feature I wish I’d had the afternoon I picked up my SP again.

The harder problem was letting a party member leave the game, train in the Safari Zone and come back. I tied the game save and the collection together with a transaction number so the device can recognize an interrupted transfer. The desktop installer also checks the flash layout, saves a recovery file and reads back its writes. You can [see the controls, test procedures and emulator credits here](Victory-Road.md).

## The screen was competing with the speaker

Yellow sounded choppy on my AIPI. At 20 MHz, sending a 128 × 128 frame to the display takes about 13 milliseconds. The emulator has about 17 milliseconds to get the next batch of audio ready. I changed the firmware so the display can finish a transfer while the processor works on the next frame. I also fixed how the mixer handles a waveform that changes partway through a sample.

I tested it on my own device with Yellow. I kept sound optional because I usually care more about how the game plays. When it’s off, the emulator skips generating the samples altogether.
