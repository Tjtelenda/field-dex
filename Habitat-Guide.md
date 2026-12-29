# Safari Zone

Open **Trainer Park → Safari Zone**. Tap **L** for the next area and **R** to visit. In a visit, **L** moves the outline between residents and then through area tools. **R** opens the highlighted resident or tool. On the idle tour, **L** wakes the Dex and **R** opens the area taking up most of the screen. A paused game or exam takes priority.

## Meet a resident

Open a resident’s care menu and choose **Likes and Pals**.

- The first card shows temperament. Tap **R** for Berry Kitchen, **L** to choose a flavor and **R** to spend one berry. Back costs nothing. A favorite gets a heart next time. It adds two bond points when the food meter has dropped by at least a quarter, or three for a Gluttonous resident.
- From the first card, **L** shows favorites. Gold text marks a discovery. Try different flavors, earn rewards together in different games, play near different decorations, provide care at different times of day and use Rest to find a favorite spot. Resting spots follow the local terrain if evolution changes a resident’s home.
- Another **L** shows roommates. **R** returns to care from either list. Sharing a home and playing together build friendship. A friend training away keeps their place.

A Lazy resident takes long naps. Curious ones find five extra coins on coin finds. Social residents make friends faster and call out to roommates. Playful residents get extra friendship from play. Timid residents take time to warm up. Adventurous residents bring an extra expedition perk. Gluttonous residents love a good meal. Two members of the same species can differ. Evolution and PC storage keep their personalities.

## What to watch for

Dawn, day, dusk and night each last 12 minutes on the Dex growth clock. Weather can change every six minutes. The clock advances with elapsed play and supported sleep time. It does not need an internet connection or real-world timezone. Watch for rain splashes, drifting shade, reef light, fireflies or a streak across the night sky.

Every 12 minutes, one area gets a three-minute **Explore** window, starting at minute five. A brighter meteor shower marks an active nighttime sign outdoors. Tap **R** on Explore, then **R** to investigate or invite. **L** leaves without claiming. In a visit, find Explore after Auto Tour. Missing a sign costs nothing. Each area gets all five types over 40 windows.

| Sign | Result |
| --- | --- |
| A rustle | Three berries, or 30 coins if the berries would overflow |
| Tiny tracks | 15 coins |
| A glint | 30 coins |
| A visitor | Invite the displayed species |
| A shadow | Invite a mystery resident and reveal its identity |

Invites respect native habitats and special unlocks. A fourth resident goes to the PC. Reserved egg and special guest slots stay protected. An unsuccessful invite does not consume the sign.

## Friendship and storage

Roommates normally gain two points per shared half hour. Add one per Social resident and subtract one if either is Timid. Play when the play meter has dropped by a quarter for another four points per roommate, or six for a Playful resident. PC and watch absences pause shared progress.

At 12 points residents become Friends. At 36 they become Close and both gain two bond points once. At 72 they are Best Pals. Look for shared naps, greetings, chases and gifts. A new arrival may follow an older roommate during its first hour. Gift animations can repeat without paying out again.

The profile reserves 4 KiB for discoveries, up to 768 pair records and an encounter claim marker. At capacity a new friendship can replace the weakest dormant record. Current roommates are protected. Rendering awards nothing and never advances game randomness.

## Host verification

From the project root with the generated field.bin in place, run

```sh
cc -O1 -fsanitize=address,undefined habitat_test.c -o /tmp/habitat_test
UBSAN_OPTIONS=halt_on_error=1 /tmp/habitat_test
```

The optional first argument is a path for 128 × 128 RGB565 frames. The test exercises real rendering and navigation code with simulated storage, time and button presses. Physical button feel, audio, frame rate and battery life require the device.
