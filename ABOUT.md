# About Field Dex

I wanted a Pokédex I could set next to a handheld game. If I had one hand on the game and couldn't remember where to go after a gym, I wanted a hint without picking up my phone. If I saw a Pokémon I hadn’t encountered before, I wanted to say its name and see the entry.

That became **Field Dex**, an offline companion built around an AIPI Lite with a 128 × 128 screen, two buttons and a microphone. The little screen turned out to be a useful design constraint. It made me decide which question each screen should answer.

![Home, professor invitation and tour screens rendered in the simulator](docs/Dex-Home.png)

## Three ways to use it

**Look something up.** Search 1,025 entries by name, number or voice. Check type advantages or a game-specific encounter location where the data is available. If speech comes back with several plausible answers, choose one. Typing just the first few letters works too.

**Return to a game.** Pick the edition and the last milestone you remember. You can get a short next step or read through a chapter. Separate bookmarks mean a quick lookup won't lose your place in the walkthrough.

**Raise a team.** A branching quiz picks a starting partner. Hatching eggs, caring for residents and playing games feed into the same collection. A trainer card tracks progress. A fully raised resident can stay with you or move into PC storage without losing its history.

![Runner, fishing and reward screens from the simulator](docs/Dex-rewards.png)

## The part I kept coming back to

When I asked for Pikachu and Meowth, the device suggested Muk both times. That taught me more about the interface than a successful demo would have. I added a way to teach the device how I pronounce an individual name, a choice screen when recognition is uncertain and a keyboard when I want to skip speech entirely. Each path gets me back to the same entry.

Field Walk extends that idea beyond the handheld. A compatible watch can carry an egg or partner, count steps while disconnected and settle the trip on the next sync. The protocol has passed host simulations. A real round trip with both devices is still on the hardware checklist.

Built by Trent Telenda under Telenda Labs, with Codex assisting implementation and testing. [Start here](README.md) · [Implementation and evidence](docs/ENGINEERING.md)
