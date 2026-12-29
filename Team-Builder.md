# My Team, Gym Help and Move Dex

These three Home apps work offline. **L** cycles, **R** selects and **double R** goes back. Hold L to advance through a long list. In the letter picker, double R returns to the rows first. In any of the three apps, hold R and say “my team”, “gym help”, “move dex”, or a leader's name. The recognizer uses a fixed vocabulary. You can also say “what should I use against Sabrina” while playing FireRed. A leader outside your edition won't silently change your game.

## Try a battle plan

1. Open **My Team**. Choose the edition if prompted. **Change Game** also changes the Dex's current game. Each of the 38 editions keeps its own six slots and progress. This is your planner, independent of the habitat and cartridge.
2. Choose **Team / Six**. Select an empty slot, type the first letters of a species and choose **Done**. Check the species and save. Selecting an occupied slot lets you edit it. Replacing the species clears its previous level and moves.
3. Enter **Set Level** and **Set Moves**. A level of zero means unset. Search by move prefix, browse a type or scroll through the learnset. Open a move and select **Set This Move** to equip it. A move can appear more than once if there are several ways to learn it.
4. Set **Progress** to badges already earned in guide order. This narrows local recommendations. For Alola use the kahunas beaten. For Legends Z-A select the available early mission group. Legends Arceus uses early Fieldlands picks. Neither Legends title has conventional gym battles.
5. **Type Coverage** reports how many members are vulnerable to the selected attack type and how many have equipped attacks strong against that defensive type. With two or more members weak to it, **Picks** looks for defensive substitutes. Otherwise it looks for an attacker. A proposed replacement never edits a slot.
6. In **Gym Help**, choose a leader and then one opponent. The planner favors equipped super-effective attacks, then level-up moves and other compatible options. Without a level it uses the opponent's level as a reference. It considers same-type bonuses, power, accuracy and defensive risk. If no teammate fits, check suggested attack types and **Local Picks**. The level next to a move is the level to learn it. Wild picks use level-up moves and selected encounter areas. Recommending a catch does not mean it already knows the move.

For a quick check in FireRed, equip Pikachu with Thunderbolt. The Water report should count one attacker. Select Misty's Staryu for an Electric recommendation. Open Thunderbolt in **Move Dex** to see its power, accuracy, PP, damage category and effect. Select **Who Learns It**, then a species to check how. Alternatively start from **By Pokemon**. Dashes mean a variable or unlisted stat.

## Boundaries

* Suggestions exclude legendary and mythical species, including those already added to your team. The reference lists still include them.
* The planner uses base species with learnsets in the selected edition. A compatible move can require an event, tutor, machine, transfer or breeding. Learnability is separate from local availability. Search omits moves with no indexed learners in that title.
* This is a type planner. It does not predict damage, the enemy's chosen move or stats. The planner accounts for some Levitate users. It does not model all abilities, held items, forms, variable damage moves, battle gimmicks or alternate battle systems. Some leader sprites depict the base species even when a different form or Tera type is shown in text.
* Learnsets, machine IDs and historical move stats follow the available data. Brief effects describe standard mechanics where edition-specific changes are missing. Versions sharing one learnset group share those records. Z-A and Legends Arceus in particular use reference stats rather than timing or style mechanics.
* The location index covers selected encounters. Progress uses a typical route order. Special conditions such as weather, time and event access are not tracked. A missing local pick does not mean a species is impossible to obtain.

## Sources and verification

The pack generator uses [PokéAPI CSV data](https://github.com/PokeAPI/pokeapi/tree/acf7a9d3a061c6865648e8dc6ce970ae664962fc/data/v2/csv), the project's encounter index and guide edition list, short modern effect notes and roster facts from Pokémon Database. See [the data license](team/LICENSE-PokeAPI.md) and [the individual gym sources](team/leaders.json). Supplementary early locations include [Aspiration Hill](https://bulbapedia.bulbagarden.net/wiki/Aspiration_Hill), [Horseshoe Plains](https://bulbapedia.bulbagarden.net/wiki/Horseshoe_Plains) and [Z-A's wild zones](https://www.serebii.net/legendsz-a/wildzones.shtml).

From the AIPI source directory, put the nine CSV files listed in team/data.sha256 under private/team-data. The hashes identify the exact inputs. The build and host tests require no network.

```sh
mkdir -p dist private
(cd private/team-data && shasum -a 256 -c ../../team/data.sha256)
python3 team/pack.py
cc -O1 -fsanitize=address,undefined team_test.c -o private/team-test
UBSAN_OPTIONS=halt_on_error=1 private/team-test
```

The 516,145-byte pack has CRC32 930ad5d6. It shares identical method and level records across editions using version masks. The firmware validates the mapped pack at startup before using it. The roster uses 74 bytes per title ID in the versioned profile extension. The host test checks 1,016,379 edition-expanded learnset entries, 316 title-specific leader battles, 2,686 location rows, title switching, journal reload, recommendations, keyboard and voice-command routing, rendering and 20,000 randomized button events. Physical microphone recognition and on-device interaction still need hands-on testing.
