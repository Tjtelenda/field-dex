# Walking expeditions

On Field Dex, open Walk Sync or choose Train from a habitat. Tap **L** to browse routes, then **R** to start sync. Radio stays off while browsing. Select your traveler on Artemis and confirm the matching code and transfer on both devices as usual. The Watch uses the existing Field Walk protocol and step counter. Destinations live on the Dex, with no GPS, tracking service or continuous connection.

## How far to go

| Route | Steps | Affinity | Find |
| --- | ---: | --- | --- |
| Woodland Trail | 2,000 | Grass, Bug | 3 fruit, plus one per affinity or personality bonus |
| Coastal Walk | 4,000 | Water, Dragon | Pearl exchanged for 30 coins, plus a Water egg in Hatch Lab |
| Mountain Pass | 6,000 | Rock, Ground | One ore automatically saves up to 50 coins on a paid evolution. Stone case requirements stay in effect. |
| Ancient Ruins | 10,000 | Ghost, Psychic | 1 fragment. Every 3 fragments give an incubator use. |
| Victory Road | 20,000 | Fighting, Fire | 2 Rare Candies |
| Secret Island | 50,000 | Flying, Dark | A visitor in the PC. Uncollected island species have priority. |

Progress carries between journeys on each route. Each completed circuit pays 10 coins. A return that completes one or more circuits earns one bundle of finds. A resident earns 2 bond for a qualifying trip. A matching type and an adventurous personality each add 2 bond and 15 coins. Eggs earn their usual heat and can bring back finds, with no bond or affinity bonus.

Full inventory converts a surplus fruit to 10 coins, a surplus candy, ore, egg or incubator use to 50 coins, and a visitor without space to 500 coins. The PC protects room for the initial egg collection and outstanding legendary visitors. Coastal eggs use their own serials and leave the next ordinary egg unchanged.

## Return and review

Open Walk Sync on the Dex. The active route appears first. **R** connects. Return the current traveler or swap on Artemis. Already walked steps always go to the original route. Only a replacement traveler starts on a newly selected route. Trips begun on earlier firmware bank to Woodland Trail. A local recall without the watch forfeits unsynced steps.

After transfer, **L** switches between stats and finds. **R** closes the report. To check it again, use **L** past Secret Island to **Last Report**, then **R**. Local pages close after one idle minute. Closing the report leaves credited rewards intact.

## Resident ribbons

Open **Inspect** and cycle past evolution pages to Ribbons. A ribbon follows its owner across evolution and PC moves. Lifetime steps and bond count immediately. The other counters begin when this update is installed.

| Ribbon | Milestone |
| --- | --- |
| Trailblazer | 100,000 accepted steps |
| Best Pals | 255 bond |
| Angler | 50 successful fishing catches as partner |
| Champion | Participate as partner in all six games in the same season, then prestige the League |
| Explorer | Complete a circuit on each of the six routes |
| Companion | Earn partner credit in all six games across any number of seasons |

## Verification

From the source root with field.bin present, run the following host test. Pass an optional output filename to capture RGB565 display frames. It exercises the actual menus, rewards, simulated journal and packet handler with stubbed radio I/O. The separate walklink/host_test.sh suite exercises both sides over a simulated link. Physical step counting, display and radio range need a paired-device test.

```sh
cc -O1 -fsanitize=address,undefined walklink/trail_test.c -o /tmp/field-dex-trails
UBSAN_OPTIONS=halt_on_error=1 /tmp/field-dex-trails
```
