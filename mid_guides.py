"""Original Field Dex route cards. Levels are suggested party targets, not boss data."""
sources=[
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Diamond_and_Pearl",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Platinum",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_HeartGold_and_SoulSilver",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Black_and_White",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Black_2_and_White_2",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_X_and_Y",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Omega_Ruby_and_Alpha_Sapphire",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Sun_and_Moon",
  "https://bulbapedia.bulbagarden.net/wiki/Walkthrough:Pok%C3%A9mon_Ultra_Sun_and_Ultra_Moon"
]
guides={}
def seq(cards):
    return [tuple(line.split('|',1)) for line in cards.strip().splitlines() if line.strip()]

def sinnoh(pt):
    return seq(("""
Twinleaf|%s
Sandgem|Enter Rowan's lab to get your Dex. Go home for the parcel, then north from Sandgem onto Route 202. Catch Shinx now for the Water gym later.
Jubilife|Deliver the parcel at school. Say yes to all three clowns and trade coupons for the Poketch. Take Route 203 east, beat your rival and get Rock Smash in the gate.
Oreburgh|Head down through the mine south of town. Talk to Roark beside a cracked rock. Return to his gym with Water, Grass or Fighting at Lv14. Hit Cranidos before it builds momentum.
Floaroma|Return west to Jubilife. Help Rowan, then smash the rocks on Route 204. Go east of Floaroma, beat the guard outside Valley Windworks and check the meadow in northwest town.
Windworks|Rescue the honey seller for the key. Unlock the plant and beat Mars. Use Fighting on Purugly around Lv16. On a later Friday check outside for Drifloon. Follow Route 205 north.
Eterna Forest|Escort Cheryl northeast. Your team heals after each fight. For a catch, knock out one wild foe first. Exit east for Eterna. Keep a bird or Fire move for the gym.
Eterna Gym|Beat Gardenia's trainers before facing her Grass team. Try Fire or Flying at Lv22. Collect Cut from Cynthia, cut into the Galactic building, beat Jupiter and visit the bike shop.
Cycling Road|Ride south on Route 206. Cut under the road to find Wayward Cave. The hidden entrance under the bridge leads to Gible. If boulders block you, return after Canalave. Go east via Route 207 and Mt Coronet.
Hearthome|Meet the girl looking for Buneary. Visit the Contest Hall. 
"""%("Meet Rowan on Route 201, choose a starter and battle your rival. Visit Lake Verity with your friend. Run east along Route 201." if pt else "Follow your rival to Lake Verity. Choose a starter from the case and beat Starly. After returning home, take Route 201 east.")).strip()+(" Talk to Fantina inside. In her gym match the blue floor shape to a red door. Use Bite around Lv26. Leave southeast." if pt else "Fantina will battle later. Take the southeast exit for Route 209. Beat your rival on the way."))+seq("""
Solaceon|%s Rest at Solaceon. Psyduck block the north road, so turn east by the cafe and cross rainy Route 215.
Veilstone|Move the gym obstacles to reach Maylene. Bring Flying for her fighters and Fire or Ground for Lucario around Lv%s. Meet Rowan's assistant near the warehouse. Win the double battle and collect Fly inside.
Valor Lakefront|Head south on Route 214, past the sealed lake. Take the hotel lobby exit to the beach and follow Route 213 west. %s
Pastoria|Raise the water on gym switches to cross rafts. Bring Electric for Gyarados and Grass for Quagsire around Lv%s. After Wake, chase the Galactic grunt east all the way past the hotel.
Celestic|Meet Cynthia for medicine. Return to Route 210 north of Solaceon, cure Psyduck and accept the charm. Cross the fog using Defog. Beat the grunt by the ruins, speak to the elder and inspect the mural. %s
"""%(("Get Defog in the last room of Solaceon Ruins. Follow the directions in the entry inscription." if pt else "Climb Lost Tower on Route 209. Talk to both women at the top for Strength."),32 if pt else 30, "Heal before your rival at the gym." if pt else "Enter the Great Marsh. Talk to the person near the entrance for Defog.",37 if pt else 30, "Beat Cyrus before getting Surf." if pt else "Get Surf from the elder."))+([] if pt else seq("""
Hearthome Gym|Return to Fantina. Solve the arithmetic on each floor to pick the right lift. Use Dark around Lv36. Avoid Normal moves against Ghosts. Surf now works outside battle.
"""))+seq("""
Canalave|Surf west of Jubilife on Route 218. Beat your rival on the bridge. Sail south of the gym to Iron Island. %s Escort Riley to earn a Riolu Egg. Keep one party space free.
Byron and library|Ride the gym lifts to Byron. Bring Fire, Fighting or Ground near Lv%s. Go upstairs in the library after the badge. Follow Rowan's orders to Lake Valor by the hotel.
Two lakes|Cross the drained lake to the cavern. Beat Saturn, then Fly home to Twinleaf. Help Rowan at Lake Verity and beat Mars. Bring Strength, Smash, Surf and Defog for the snow route.
Route 217|Enter Mt Coronet from Celestic via Route 211. Push the boulder north, cross the foggy basement and exit to Route 216. In the blizzard find Rock Climb behind a house on the west edge. Head east at Acuity.
Snowpoint|Slide downhill to smash large snowballs. Clear the middle lane. Bring Fire or Fighting about Lv%s for Candice. Return west to Lake Acuity, then Fly to Veilstone.
Galactic HQ|Talk to the grunt outside HQ. Get the Storage Key nearby. Use it at the warehouse and search the basement for the Galactic Key. Open HQ, use warp panels to reach Cyrus, then beat Saturn and release the trio.
Spear Pillar|Enter Coronet from Route 207. Surf across the north pool, Rock Climb and follow the upper caves through snow. At the summit help your rival beat Mars and Jupiter. %s
"""%("Get Strength from Riley there." if pt else "The boat returns here.",41 if pt else 39,44 if pt else 42,"Follow Cynthia through the portal." if pt else "Beat Cyrus, save before Dialga or Palkia and resolve the encounter."))+(seq("""
Distortion World|Jump between slabs and follow the lake trio. Push each boulder through the hole by a spirit, then into the pit it guards below. Meet Cynthia. Beat Cyrus and face Giratina. Exit via the portal and visit Rowan.
""") if pt else [])+seq("""
Sunyshore|Return to Valor Lakefront. Go east on Route 222. Send Volkner back from the lighthouse. Rotate gym walkways with switches. Use Ground near Lv50. %s Collect Waterfall from Jasmine on the north beach.
Victory Road|Surf up Route 223 and climb the falls. Bring Strength, Rock Smash, Rock Climb, Surf and Waterfall. Cross upper bridges, move boulders and climb the inner falls. Heal before the rival battle at League entry.
Elite Four|Stock Revives and Full Restores. Aim around Lv%s. Use Fire or Flying on Aaron, Grass on Bertha, Water on Flint and Dark on Lucian. Switch if a second type resists your lead.
Cynthia|No type hits Spiritomb super effectively here. Open with strong neutral moves. Save Electric for Milotic and a fast Ice attack for Garchomp. After credits, visit Rowan with your regional sightings completed.
Battle Zone|Missing a legend in the Dex? Speak to the elder in Celestic about the other mascot. With the National Dex, sail from Snowpoint, take Route 225 north and work east toward Stark Mountain with Buck.
"""%("Use a physical Ground attack on Electivire." if pt else "Switch to Grass against Octillery.", "58-62" if pt else "62-66"))
guides['dp']=sinnoh(False)
guides['pt']=sinnoh(True)
guides['hgss']=seq("""
New Bark|Choose a starter in Elm's lab. Walk Route 29 west and finish the Cherrygrove tour. Go north on Route 30. Take the right fork to Mr Pokemon for an Egg and Dex. Return to Elm via your rival.
Violet|Give Elm the Egg. On Route 30 take the left path this time. Turn west on Route 31 to Violet. Climb Sprout Tower and beat the elder. Use Rock around Lv13 for Falkner. Visit the Mart with room for an Egg.
Union Cave|Travel south on Route 32. Get the Old Rod in the Center before entering Union Cave. Take the exit southeast to Route 33. Return with Surf on Friday to look for Lapras downstairs.
Azalea|See Kurt in the northwest house. Follow him down Slowpoke Well east of town and defeat Proton. Ride the gym spiders, switching tracks to reach Bugsy. Rock hits Scyther twice over. Aim Lv17.
Ilex Forest|Heal for your rival, then enter the forest west. Step on sticks to turn the birds away. Approach each from behind. Teach Cut and clear the tree. Find the Headbutt tutor on a side path. Exit north to Route 34.
Goldenrod|Take the Radio Tower quiz. Answer yes, yes, no, yes, no. Whitney returns to her gym. Trade Drowzee for Machop in the department store if stuck. Fight at Lv20. Speak to Whitney again for the badge.
Route 36|Get the SquirtBottle at the flower shop near the gym. Follow Route 35 north, then cut east or cross National Park. Save before watering Sudowoodo. Follow Route 37 north to Ecruteak.
Ecruteak|Rescue the dancer in the theater for Surf. Enter Burned Tower northwest, beat your rival and descend to release the beasts. Use Bite at Lv25 for Morty. His Ghosts have Levitate. Bring sleep cures.
Olivine|Go west on Route 38 and south past the farm. Climb the lighthouse stairs. Step outside through the bright wall opening and drop onto the ledge to continue. Jasmine needs medicine. Ride the lift down.
Cianwood|Surf southwest from Route 40 past the whirlpools. Collect SecretPotion from the pharmacy. Climb the gym stairs and turn the winch above Chuck. Flying or Psychic near Lv31 works. Speak to his wife outside for Fly.
Jasmine|Take the elevator up and heal Ampharos. Challenge Jasmine back at the gym. Use Ground against Magnemite and Water against Steelix near Lv35. Fly to Ecruteak. Surf east on Route 42 to Mahogany.
Lake of Rage|Go north via Route 43. Take the grass to avoid the Rocket toll. Save before the red Gyarados. Meet Lance by the lake, then enter the Mahogany shop with the odd tree beside it.
Rocket HQ|Use the computer to stop statue alarms. Beat trainers for two passwords. Find Petrel, then trail Murkrow to the generator door. Fight alongside Lance and stop three Electrode. You get Whirlpool.
Pryce|Slide on ice, pushing blocks into stopping points. Use Electric for Seel and Dewgong, then Water for Piloswine near Lv34. With seven badges check Elm's call. Fly to Goldenrod.
Radio Tower|Get a disguise in the tunnel photo area. Enter the tower. Beat Petrel upstairs for the Basement Key. Go back underground, unlock the eastern door and beat your rival. Press switches 3, 2, 1.
Director rescue|Reach the real director in the warehouse for the Card Key. Return to Radio Tower 3F. Open the shutter and beat the executives. After Archer, get a Wing. Return to Mahogany and take Route 44 east.
Ice Path|Slide to the first ladder. Take Waterfall near the man. Drop four boulders through separate holes using Strength. Below, use them as stops. Push the stranded dancer from behind before leaving.
Blackthorn|Rotate and slide gym platforms to reach Clair. Use Ice against Dragonair, Electric on Gyarados and strong neutral moves on Kingdra at Lv41. After winning Surf behind the gym into Dragon's Den.
Dragon's Den|Whirlpool past the spiral. Enter the shrine and favor friendship, kindness and training all kinds. Get your badge and meet Clair near the exit. Return with space for a Dratini. Visit Elm for the Master Ball.
Kimono Girls|Stock healing items. Win five consecutive battles at Ecruteak theater around Lv42. HeartGold goes to Bell Tower north in town. SoulSilver takes the northeast Whirl Islands entrance with Flash, Surf and Whirlpool.
Tower or islands|In Bell Tower climb using ramps then teleport pads. In Whirl Islands stay high at the first fork and show the Silver Wing to the monk. Save before your mascot. Return home to New Bark.
Indigo Plateau|Surf east via Route 27. Climb and descend Tohjo Falls. Follow Route 26 north. Use Strength in Victory Road. Heal for your rival at the exit. Buy Revives and Ice coverage. Aim Lv47-50.
Lance|Use Dark for Will, Psychic for Koga and Bruno, and Fighting for Karen's Umbreon. Open with Electric on Gyarados. Use Ice against three Dragonite and Rock on Charizard. After credits, see Elm.
SS Aqua|Sail from Olivine. Find the resting sailor in a cabin. Visit the captain, play hide and seek with the girl and search the lower deck. Disembark in Vermilion. Cut to the gym. Check adjacent trash cans. Use Ground at Lv53.
Saffron|Head north on Route 6. Warp around Sabrina's gym with a Dark attacker around Lv55. Visit Copycat for her lost doll quest. Get it at Vermilion's fan club and bring it back for a train pass.
Power Plant|From Cerulean take Route 9 east and Surf south before Rock Tunnel. Talk to the manager inside. Return to Cerulean Gym and chase the thief north to the bridge. Search the floats at the gym for the Machine Part.
Cerulean|Return the part to restore power. Collect the radio expansion in Lavender Tower's radio building. Follow Route 25 past the trainers and interrupt Misty's date. Bring Electric and Grass for her gym near Lv54.
Celadon|Go west of Saffron. Cut into Erika's gym, weave past arches and use Fire or Flying around Lv56. Take a bike west to Cycling Road. Ride downhill then east to Fuchsia.
Fuchsia|Watch the reflections along invisible walls. Beat the real Janine near the center with Psychic or Ground at Lv50. Head east through the coastal routes or Fly to Vermilion for Route 11.
Pewter|Tune the radio at the top of the dial to Poke Flute and talk to Snorlax. Cross Diglett's Cave, cut north to Pewter. Grass covers Brock's team near Lv54. A man in town has the other Wing.
Pallet and Seafoam|Travel south through Viridian Forest and Viridian. Surf south from Pallet to Cinnabar. Meet Blue. Surf east on Route 20 to the Seafoam gym. Defeat trainers to clear a path. Use Water for Blaine at Lv55.
Viridian|With seven Kanto badges speak to Blue on Cinnabar. Follow arrows through his gym. Take Ice, Electric and Water near Lv60 for his mixed team. Report all 16 badges to Oak in Pallet for Rock Climb.
Mt Silver|Go west from Viridian across Route 22 and through the gate to Route 28. Stock healing and climb to the summit using Rock Climb. Face Red near Lv85. Lead Ground for Pikachu, bring Fighting for Snorlax and plan for hail.
""")

guides['bw']=seq("""
Nuvema|Open the gift. Battle both friends and visit Bianca at home. Meet Juniper in the lab, then go north on Route 1. Catch Lillipup for reliable early damage. Learn to heal in Accumula and meet N by the plaza.
Striaton|Cross Route 2. Beat Cheren inside the school. Go east into the Dreamyard for a free elemental monkey. At Lv14 it covers the leader's monkey. Step on the panel that beats each curtain's type.
Dreamyard|Visit Fennel upstairs in town for Cut. Cut the Dreamyard tree and help Bianca fend off Plasma. Return to Fennel for the C Gear and leave town west onto Route 3.
Wellspring Cave|Beat Cheren and follow him northwest to recover a stolen partner. Catch Roggenrola to resist Normal moves. Head south past the twins, then west to Nacrene. Look for shaking grass to train against Audino.
Nacrene|Read the children's book at the gym, then follow the Patrat, train and food clues. Move the last shelf. Try Fighting from outside Pinwheel Forest at Lv20. Protect against Watchog's strong Retaliate after Herdier faints.
Pinwheel|Follow Burgh west. Take the winding left trail through hollow logs rather than the straight road. Recover the skull from the last grunt. Walk north to Skyarrow Bridge. Get the Quick Claw in the gate on the way to Castelia.
Castelia|Check the gym street at the west end. Meet Burgh at Prime Pier and follow Iris to Plasma near the gym. Push through honey and stand on switches. Use Fire or Flying near Lv23. Heal for Bianca at the north gate.
Desert Resort|Battle Cheren on Route 4. Detour northwest to Relic Castle. Walk around sand pits without running. Take a fossil and revive it in Nacrene. Return to Route 4 and head north to Nimbasa.
Nimbasa|Help the Day Care man for a bike. Follow N into the amusement park and ride the big wheel. Take the gym coasters and step on switches. Rock beats airborne Emolga. Ground beats Zebstrika at Lv27.
Driftveil|Take Route 5 west. Beat Cheren, meet Alder and cross the drawbridge. Check moving shadows for Ducklett. Head south to Cold Storage and enter the warehouse on the left.
Cold Storage|Slide between crates to reach the open container in the far corner. Battle the grunts. Back at the gym use platform arrows to descend to Clay. Use Grass on Palpitoad and Water on Excadrill near Lv31.
Route 6|Beat Bianca outside town for Fly. Follow the bridges northwest. At Chargestone Cave approach the web for Clay's help. Keep Repels handy. Get the Lucky Egg from Juniper inside for faster training.
Chargestone|Push the small blue rocks toward larger crystals. Cross the suspension bridge, descend and beat Plasma. Climb back up on the far side. Save before N near the northeast exit. Meet Skyla by the runway.
Celestial Tower|Take Route 7 northeast. Walk steadily along the narrow planks. Take the north fork to the tower. Heal at the nurse after battling her. Climb to Skyla and ring the bell. Return to Mistralton.
Mistralton|Enter each cannon from the side opposite where you want to land. Use Electric against Swanna at Lv35. Head east on Route 7 toward Twist Mountain. Beat Cheren for access to Surf from Alder.
Surf detour|Optional. Surf east from Route 6 into Mistralton Cave. Bring Flash and Strength. Go upstairs twice and save before Cobalion. This opens access to Virizion in Pinwheel Forest. Return to Route 7.
Twist Mountain|Follow the outer rim clockwise from doorway to doorway. Look for the doctor to heal. Winter snow opens shortcuts through the center. Descend to Cheren near Plasma, then take the exit to Icirrus.
Icirrus|Step on curved ramps and switches to change your path on the ice. Bring Fire or Fighting around Lv39 for Brycen. After the badge follow the others north to Dragonspiral Tower with Strength.
Dragonspiral|Use fallen pillars as bridges. At the circular floor cross between rings where gaps allow. Stock healing for several grunts in a row. Watch N at the top. Fly to Nimbasa and walk south to Desert Resort.
Relic Castle|Return to the castle. Walk along the edge of each pit to pass it, drop into the center to descend. Reach Alder at the bottom. Fly to Nacrene Museum to receive your stone. Return to Icirrus.
Tubeline Bridge|Go east on Route 8. Defeat Bianca at the bridge. Continue on Route 9 to Opelucid. Listen to the speech and follow Iris home for the dragon story. Buy healing items before the gym.
Opelucid|Step off high ledges onto the dragon switches. Walk up the necks as they pivot. Bring Ice at Lv43 against Drayden in Black or Iris in White. Get the Master Ball outside. Leave north on Route 10.
Victory Road|Fight Cheren and walk through the badge gates. Enter the mountain. Slide down the correct outer slopes to reach doors below. Push boulders for shortcuts. Check the upper cave for Terrakion after battling Cobalion.
Elite Four|Aim for Lv50-54. Use Dark for Shauntal and Caitlin, Fighting for Grimsley and Flying or Psychic for Marshal. Heal between rooms. Inspect the central statue, climb the stairs and follow N into the castle.
N's Castle|Use the side rooms to heal and change teams. Save before Reshiram in Black or Zekrom in White. Catch your dragon. Against N use Electric on Carracosta when safe and Fire on Klinklang.
Ghetsis|Avoid wasting turns on Cofagrigus. Grass hits Seismitoad twice over. Bring a sturdy Fighting attacker for Hydreigon. After credits see Looker at home. Travel east from Opelucid into the higher level routes.
Unova return|Cross Village Bridge to Lacunosa. Go east then north into Giant Chasm. Reach the center pond to change the terrain and approach Kyurem. Train toward Lv75 before facing the League again for Alder.
""")
guides['b2w2']=seq("""
Aspertia|Meet Bianca at the northwest lookout and choose a starter. Beat Hugh. Visit the Center and take Route 19 east to Floccesy. Follow Alder to the north of town and leave east on Route 20.
Floccesy Ranch|Take the upper path into the ranch. Beat Hugh, deliver his map and search northeast for Herdier. Find Riolu in the grass if you want Fighting coverage. Return to Alder for two lessons.
Aspertia Gym|Go through the school to the outdoor pitch. Beat both students before Cheren. Around Lv13, hit hard while he uses Work Up. Return to Route 20. Walk past the hiker, down the steps and east.
Virbank|Train in the complex south of town. Catch Magnemite to block Poison. Enter the club by the water. Beat both musicians then Roxie near Lv18. Use Electric for airborne Koffing and Fire on Whirlipede.
Pokestar Studios|Follow the producer north, watch the movie and film one scene. Save the movie when asked. Go to the harbor. Battle Plasma and chase the escaping grunt west onto Route 20. Return to the dock for Castelia.
Castelia Sewers|Find the empty gym. Follow Iris to the eastern pier. Go left through the sewer with Hugh and defeat Plasma. The stairs to the sunny grass lead to a rare Eevee. Backtrack to the gym.
Burgh|Enter silk cocoons from different directions to change exits. Use Flying for Leavanny and Water against Dwebble near Lv24. Head north. Meet Colress, then battle him by the Crustle on Route 4.
Join Avenue|Optional. Go west to Desert Resort. Enter Relic Castle and look for Sandile to block Electric moves. Return to the north road, pick a greeting in Join Avenue and continue to Nimbasa.
Nimbasa|Visit the amusement park east. Finish the old roller coaster gym first. Enter the catwalk building and beat Elesa at Lv30. Use Rock against Emolga and Ground against the rest. Help Hugh with Plasma near the west exit.
Route 5|Bianca shows you a Hidden Grotto and gives Fly. Beat Charles to clear the road. Cross Driftveil Drawbridge. In Driftveil head uphill to the old Plasma house. Battle Rood. Return with a free slot for N's Zorua.
Driftveil Gym|Ride belts across the dark gym. Use lit platforms to see where paths connect. Aim Lv33. Use Water on Clay's Excadrill. Exit south for the World Tournament. Save before committing to the bracket.
World Tournament|Enter the Driftveil event. Beat Hugh, Cheren and Colress. Follow Hugh south aboard the frigate. Clear the deck with your allies. Afterward go northwest out of Driftveil onto Route 6.
Relic Passage|Optional. Enter the tunnel beside the tournament and take the side exit to Relic Castle. Save before facing Lv35 Volcarona. Try status moves. Return to Route 6 for Surf from Cheren at the weather lab.
Chargestone Cave|Follow Route 6 across the river into the cave. Push floating rocks toward larger ones. Take the lower passage past the bridge. Defeat the doctor to heal. Climb northeast and exit for Mistralton.
Mistralton|Visit Juniper on the first floor of Celestial Tower off Route 7 for a Lucky Egg. At the gym hide behind walls during wind gusts. Bring Electric for Swanna and Fire for Skarmory at Lv39. See Skyla at the airport.
Lentimas|Fly with Skyla. Check the Strange House to the east. Revisit its shifting rooms for the Lunar Wing. At Reversal Mountain join Bianca. If lost seek the eastern side and leave together for Undella.
Undella|Heal before Hugh at the north exit. Follow Route 13 along the beach. Save before Cobalion on the way. Head into Lacunosa, hear the story and help Hugh with Plasma. Leave west onto Route 12.
Village Bridge|Walk west through the grass and over the houses on Village Bridge. On Route 11 save before Virizion. Go west to Opelucid. If low on supplies, Route 9 west has a department store.
Opelucid|Ride the dragon and pick battles on the side heads to ascend. Use Ice or Dragon around Lv48 for Drayden. Follow him home. Fight Plasma in the frozen streets. Search the east edge for the Shadow Triad.
Marine Tube|Fly to Undella. Enter the building by the tube and walk under the sea to Humilau. Head north among the houses until Marlon appears. Return to his gym. Use lily pads to cross.
Humilau|Use Grass for Carracosta, Electric for Wailord and Dark or Electric for Jellicent around Lv51. Take Route 22 west. Meet Colress by Terrakion for the machine. Go back to Humilau.
Seaside Cave|Surf south on Route 21. Enter the cave from the north. Reach the eastern doorway blocked by Crustle. Use the Colress Machine. Defeat or catch it. Join Hugh at the frigate.
Plasma Frigate|Board the ship. In Black 2 battle grunts for the Plasma Card and password hints. Change pipe paths with red switches. In White 2 use green teleporters to reach four switches. Defeat Zinzolin. Return to Route 22.
Giant Chasm|Enter from Route 22 and descend toward the crater. Follow the ice up to the ship. The puzzles trade roles. Black 2 uses teleporters, White 2 needs a card and password. Check every grunt for a clue.
Final showdown|Beat Colress and the Shadow Triad. Follow Ghetsis into the cave. Defeat fused Kyurem before fighting Ghetsis. Use Fighting on Hydreigon and Grass on Seismitoad. Exit the chasm west toward Route 23.
Victory Road|Bring Surf and Strength. Head north from Route 23 through the badge checkpoint. Explore the ruins and climb the mountain. Push rocks into pits for shortcuts. Heal for Hugh at the summit. Keep his Thunderbolt TM.
League|Aim Lv57-60 on normal difficulty. Dark beats Shauntal and Caitlin. Use Fighting on Grimsley and Flying against Marshal. Bring Ice for Iris and a way to break Haxorus's Focus Sash before it sets up.
After Iris|Return to Victory Road and follow the Zoroark down to N's castle. Battle N. Take his stone to Dragonspiral Tower to catch the dragon. Then return to Giant Chasm for Kyurem and the DNA Splicers.
""")

guides['xy']=seq("""
Vaniville|Get dressed upstairs. Take Route 1 to the friends in Aquacorde, choose a partner and defeat Shauna. Deliver the letter to Mom. Return north, learn to catch on Route 2 and enter Santalune Forest.
Santalune|Talk to Shauna for healing in the woods. Search for Pikachu. Leave via Route 3 and battle the skater for skates. In the gym follow thick web strands. Use Electric for Surskit and Fire or Flying for Vivillon at Lv12.
Lumiose south|Meet Alexa outside the gym for Exp Share. Travel up Route 4. Enter the lab, ride to 3F and beat Sycamore for a Kanto starter. Meet friends at Cafe Soleil. Take Route 5 southwest to Camphrier.
Camphrier|Visit Shabboneau Castle, then follow the road west to the sleeping Snorlax. Turn north up Route 6. Visit Parfum Palace. Check the garden for Cut. Corner Furfrou with Shauna in the hedge maze.
Parfum Palace|Leave Shauna at the bottom center entrance and chase Furfrou to the upper half. Move her to block one side and approach from the other. Return upstairs to the balcony. Take the flute to Route 7 and save before Snorlax.
Ambrette|Continue west past the Day Care. Take the lower Connecting Cave tunnel toward Ambrette. Descend Route 8 and visit the fossil lab. Ride Rhyhorn over Route 9 east. Break rocks to find Glittering Cave.
Glittering Cave|Follow the main tunnels to Team Flare. Help your rival and meet the scientist. Jaw yields Tyrunt, Sail yields Amaura. Revive it at the lab. Exit through the aquarium and go north along the beach to Cyllage.
Cyllage|Pick a bike color at the shop. Ride uphill for Strength from Grant. Climb the gym walls. Fighting hits both fossils and Steel hits Amaura especially hard. Aim Lv25. Leave north along Route 10.
Geosenge|Follow the grunt northwest to the dead end. Head east, battle Korrina and take Route 11 to Reflection Cave. Use mirrors to spot hidden passages. Psychic and Fairy moves will help in Shalour.
Shalour|Visit the Tower of Mastery and battle your rival. Return to the skating gym. Beat all skaters to raise rails. Use Psychic or Flying at Lv32. Climb the tower, equip the Mega Ring and win the Lucario duel.
Route 12|Get Surf at the east gate. Take a free Lapras with room in your party. Ride Skiddo over ledges at the ranch to reach items. Go east to Coumarine. Pick up Fly by the seaside monorail and ride it uphill.
Coumarine|Defeat your rival outside. Swing on ropes around the tree and climb to Ramos. Fire handles Grass at Lv34. Rock is excellent for Jumpluff. Leave south through the gate to Route 13.
Power Plant|Follow the southwest path to a grunt on a metal bridge. Check the big rock nearby for the Power Plant Pass. Use the west door and defeat Team Flare inside. Exit the badlands south to Lumiose.
Lumiose Gym|Meet Shauna at Prism Tower. Use the lift by each correct silhouette. Look for Pikachu, Fletchling and Panpour, then remember which screen showed Vivillon. Bring Ground for Clemont and Rock for Emolga around Lv37.
Route 14|Visit Lysandre Cafe near Magenta Plaza when invited. Meet friends at the north gate and beat your rival. Pass the swamp and visit the scary house. Cross the bog into Laverre. Head north when you win.
Laverre|Move between dollhouse rooms on warp tiles. Aim Lv42. Steel attacks help against Fairy but switch to Fire or Ground for Mawile. Visit the Ball Factory north of town. Climb the catwalks and reverse the conveyors.
Dendemille|Help your rival in the president's office. Follow Route 15 east through the leaves. Try the ruined hotel with fancy skating tricks later. From Dendemille take the northern bridge toward Frost Cavern.
Frost Cavern|Use diagonal movement on the ice to reach blocked corners. Surf across water, drive off Flare and talk to Abomasnow for its Mega Stone. Ride Mamoswine through Route 17. Break the rocks toward Anistar.
Anistar|Beat your rival. Step onto the gym center to reveal the path and use teleporters to switch layers. Bring Dark for Olympia plus Electric for Sigilyph near Lv48. After the broadcast Fly to Lumiose.
Lysandre Labs|Battle the staff inside Lysandre Cafe and open the cupboard. Beat Lysandre. Use spinning tiles and warp pads to reach the scientist with the Lift Key. Visit B2 then B3. The weapon activates either way.
Geosenge HQ|Return to Geosenge. Enter the northwest rock passage and beat Lysandre again. Follow the stairs with your rival, fight the admins and save before the mascot. Catch Xerneas in X or Yveltal in Y. Prepare Electric for Mega Gyarados.
Couriway|Take Route 18 south of Anistar. Terminus Cave is optional now. Battle Sycamore in town. Search the train platform for a keepsake and get Waterfall from Shauna after the friend battles on Route 19.
Winding Woods|The Snowbelle leader is away. Go southwest into Route 20. Head west to the twins. Take southern paths past the large trees, then west to the sunny clearing. Speak to Wulfric in Pokemon Village and Fly back.
Snowbelle|Rotate the gym blocks until bridges line up. Use Fire on Abomasnow and Avalugg. Try a physical Fighting move on Cryogonal. Aim Lv59. Go west on Route 21 to the badge gate with Surf and Strength.
Victory Road|Move boulders to open shortcuts between cave entrances. Heal by the ruined stones and prepare for your rival. Waterfall opens bonus paths. Stock healing in the League and build toward Lv64-68.
Elite Four|Visit the four rooms in any order. Ground covers Steel and Fire. Electric helps against Water. Use Fairy for Dragons and Ice for Noivern. Heal before riding the last elevator.
Diantha|Use Electric on Hawlucha and Ice on Goodra or Gourgeist. Fighting drops Aurorus quickly. Save a physical Steel move for Mega Gardevoir. After credits visit Lumiose Station for the Kiloude pass.
Mega Stone hunt|Try at least one Battle Maison fight in Kiloude. Beat your rival at the north pond, then meet Sycamore at Anistar's sundial. Search sparkling spots from 8 to 9 PM with the upgraded ring.
""")
guides['oras']=seq("""
Littleroot|Set your bedroom clock. Visit the neighbor upstairs. Rescue Birch on Route 101 using a starter from his bag. Beat your rival north of Oldale on Route 103. Return to the lab. Practice sneaking slowly toward tails.
Petalburg|Travel west on Route 102. See Dad in the gym and help Wally catch Ralts. Head west again on Route 104, then north into Petalburg Woods. Defend the Devon worker and continue to Rustboro.
Rustboro|Get Cut at the cutter's house and Quick Claw at school. Water or Grass hits Rock hard near Lv14. Beat Roxanne. Follow the thief east on Route 116 to Rusturf Tunnel and recover Peeko and the parts.
Devon|Return to Devon for the letter. Walk south through the woods. Enter the shore cottage on Route 104 and speak to Briney. Sail to Dewford. Get an Old Rod from the fisherman in town.
Dewford|Light gym switches to see the floor before crossing. Try Flying or Psychic around Lv16. After Brawly take Route 106 west. Enter Granite Cave and follow the passage to the mural. Deliver the letter to Steven.
Slateport|Sail with Briney to Route 109. Visit Stern's shipyard and speak to Dock. Go upstairs at the museum, defend Stern and deliver the parts. Talk to the familiar grunt downstairs for Thief. Head north.
Route 110|Enter the Trick House for optional puzzles. On the lower path under Cycling Road heal before your rival around Lv20. Use the Dowsing Machine to search the grass. Follow the route into Mauville.
Mauville|Help Wally at the gym and pick up Rock Smash from his uncle. Get a Mach Bike for slopes. In the gym hit switches to open electric fences. Ground handles Wattson's team near Lv21, especially Magneton.
Verdanturf|Optional. Go west on Route 117. Smash the rocks separating the couple in Rusturf Tunnel for Aggronite. Return to Mauville. Smash the rocks north on Route 111, turn west onto Route 112 and get Strength from your rival.
Fiery Path|The cable car is blocked. Cross Fiery Path and head east back to Route 111. Heal at the rest house. Follow Route 113 west through ash. Get a Soot Sack at the workshop. Meet your rival in Fallarbor.
Meteor Falls|Visit Professor Cozmo's home. Cross Route 114 southwest into Meteor Falls. Help your rival fight for the meteorite. Get back to Route 112 at the south mouth of Fiery Path and ride the cable car.
Mt Chimney|Go up past the fighting teams. In Omega Ruby use Water for Maxie's Camerupt. In Alpha Sapphire use Fighting for Archie's Sharpedo. Take the southern exit down Jagged Pass and turn west to Lavaridge.
Lavaridge|Ask the woman near the hot springs for an Egg with a spare slot. Use floor jets to switch gym levels. Bring Water or Ground around Lv28. Watch for Overheat. Get Go Goggles from your rival.
Desert and Norman|Optional. Return to Route 111 desert. Pick Root for Lileep or Claw for Anorith. Revive it at Devon. At Petalburg choose a door each round. Fighting helps at Lv30. Protect when Slaking attacks, then hit on its idle turn.
Route 118|Get Surf at Wally's home. From Mauville Surf east. Join Steven on Southern Island. Win the double battle to meet Latios in Omega Ruby or Latias in Alpha Sapphire. Return to shore and turn north onto Route 119.
Weather Institute|Take the long grass path north. Heal in the institute bed and defeat the invaders upstairs. Collect Castform, cross the bridge and beat your rival for Fly. Head north then east to Fortree.
Fortree|A hidden creature blocks the gym. Follow Route 120 east and south onto the bridge. Use Steven's Devon Scope on Kecleon. Return to the gym. Push gates from different sides. Electric helps, but save Ice for Altaria at Lv35.
Mt Pyre|Cross the Route 120 bridge and continue onto Route 121. Turn south and Surf on Route 122. Enter the mountain from its south face. Take the outside climb through fog to the elders. Fly to Slateport after the summit.
Submarine theft|Find Stern outside Slateport Harbor. Follow him inside. Return to Route 121 and head east to Lilycove. Beat your rival at the store if shopping. Surf north from the eastern beach into the team's hideout.
Lilycove hideout|Use the warp pads. Detour through rows of pads to the boss's room for a Master Ball. Two balls are Electrode. Beat the admin by the sub. Surf east on Route 124 past the Wailmer toward Mossdeep.
Mossdeep|Stand on the floor switches to move floating paths. Target Lunatone and Solrock with Water, Dark or Grass at Lv45. Levitate blocks Ground. Visit Steven after the badge for Dive and the suit.
Seafloor Cavern|Surf south on Route 127 to Route 128. Dive into the dark trench and look for a cave holding the submarine. Surface inside. Bring Smash and Strength. Ride currents and clear the boulder room to reach the leader.
Sootopolis|Go northwest to Route 126. Dive outside the white crater, enter the southern underwater tunnel and surface. Meet Steven and Wallace by the cave. Take the suit into the Cave of Origin. Save before the final descent.
Cave of Origin|Catch Primal Groudon in Omega Ruby or Primal Kyogre in Alpha Sapphire. Harsh sun blocks Water against Groudon. Try Ground. Bring Electric for Kyogre. Afterward get the Eon Flute. Enter the gym.
Wallace|Cross each ice tile once without stepping back. If you fall, climb out and retry the panel. Use Electric for Water, Grass for Whiscash and a strong physical attack on Milotic near Lv46. Get Waterfall after you win.
Ever Grande|Surf east along Route 128 to the waterfall and climb it. Heal at the Center. Bring Surf and Strength through Victory Road. Flash helps below. Cross the bridges, then prepare for Wally and Mega Gallade near the exit.
League|Aim Lv55-59. Use Fighting versus Sidney, Dark against Phoebe, Electric or Fighting for Glacia and Ice for Drake. Heal between rooms. Keep Fire, Water and Ground coverage for Steven.
Steven|Use Electric on Skarmory, Water against Armaldo and Ground on Aggron. Save Fire, Ghost or Dark attacks for Mega Metagross. After credits check on your neighbor to start the Delta Episode.
Delta Episode|Visit Wally in Petalburg and Steven at Devon. Check Granite Cave's mural. Visit Mossdeep Space Center and climb Meteor Falls with Waterfall to find Steven. Return to Devon, defend the Space Center and chase the team to Lilycove.
Sky Pillar|Search the boss's room at the hideout. Check in with Steven and meet Wallace at Sootopolis. Surf east of Pacifidlog to Route 131. Beat Wallace and climb Sky Pillar. Stock balls and save for Rayquaza and Deoxys.
""")

def alola(ultra):
    return seq("""
Iki Town|%s Help Lillie on Mahalo Trail. Cross the rope bridge to Nebby, then return to Iki. Battle Hau at the festival. Visit Kukui at the beach lab below home and follow Lillie to school.
Trainers School|Find trainers near the track, grassy enclosure and inside the building. Beat all four, then go upstairs for the teacher. Look for Magnemite by school. Visit the photo shop and check Hau'oli Marina for Ilima.
Route 2|Go north beyond the Tauros. Check the cemetery for Ghosts. Help at Berry Fields. %s Heal near the entrance to Verdant Cavern and bring a Fighting move at Lv12.
Verdant Cavern|Inspect the dens. Chase the last target until Skull blocks escape holes. Defeat all three, then take the crystal at the back. Sun versions face Gumshoos, Moon versions face Raticate. Fighting is especially good in Moon.
Route 3|Follow the cliffs to Melemele Meadow. Search yellow flowers for Nebby. %s Leave with Lillie and beat Hau. Take the southern road back to Route 1 and return to Iki.
Hala|Bring Flying or Psychic at Lv16. Save a strong hit for Crabrawler. After the battle charge with Tauros to break rocks south of your house. Ten Carat Hill hides Rockruff in the far clearing. %s
"""%(("Choose your starter on Route 1 and head to Iki." if ultra else "Follow Kukui up Route 1 to Iki. Meet Lillie before choosing a starter."),"Visit Big Wave Beach west of the road." if ultra else "Fight the Skull pair at the berry tree.", "Crawl through the flower tunnel and find Nebby inside Seaward Cave." if ultra else "Look on the far side beyond the rocky ledge.", "Visit the Alola Photo Club, then Mantine Surf from Big Wave Beach." if ultra else "Join Kukui at the marina and sail to Akala."))+seq("""
Heahea|Check the hotel on the way to Route 4. Travel northeast to Paniola and beat Hau. Meet Mallow at the ranch. Use Stoutland to sniff out buried items. An attendant at the nursery has an Eevee Egg.
Route 5|The south road is blocked. Head north from the ranch. Beat Gladion and heal at the Center before turning west to Brooklet Hill. Follow Lana and use Lapras to investigate the splashing water.
Brooklet Hill|%s Receive the Fishing Rod. Try bubbling spots before running past them. Return to the ranch, show Waterium Z to clear the southern road and follow Route 6.
Royal Avenue|Help Hapu on Route 6. Turn east for the dome. In a Battle Royal earn knockouts before someone loses their last partner. After meeting Kiawe follow Route 7 north into Wela Volcano Park.
Wela Volcano|Climb through the cave and heal near the top. Watch the dancers for changes. %s Water or Ground works near Lv23. Use Charizard to revisit old towns. Head north through the tunnel from Route 7.
Lush Jungle|Follow Route 8 to the forest above Route 5. %s Bring Fire or Flying around Lv25. Lurantis can charge Solar Blade in one turn during sun. Hit it with a Z Move before its helpers take over.
"""%(("Chase the fish downstream to the den. Use Electric, Flying or Rock against Araquanid near Lv21. Avoid Fire even though it is a Bug." if ultra else "Follow the rain to the last pool. Use Electric or Grass on Wishiwashi near Lv20. Keep hitting until its school breaks up."),("Look for the hiker, then Alolan Marowak. Normal attacks miss this Ghost." if ultra else "Watch the center dancer, the hiker and finally Salazzle. Ground hits Salazzle twice over."),("Gather Mago Berry, Honey and Big Root. Choose sites away from feeding Pokemon to avoid extra battles." if ultra else "Use Stoutland to gather Tiny Mushroom, Mago Berry, Revival Herb and Miracle Seed. Tauros breaks blocking rocks.")))+seq("""
Diglett's Tunnel|Fly to Heahea. Visit the research lab and meet Burnet. Take the tunnel by the city exit with Tauros. Help Hau against Skull. Cross Route 9 to Konikoni. Check Olivia's jewelry shop for her message.
Olivia|Walk back east from Konikoni. Pass Memorial Hill and the outskirts to the Ruins of Life. Bring Water or Fighting for Rock at Lv28. Save a fast attack for Lycanroc. Fly to Heahea and head east for Hano Grand Resort.
Aether Paradise|Meet Faba in the hotel and take his boat. Ride the lift to the conservation area. Follow the path to Lusamine and battle the visitor. On Ula'ula beat Hau and find Kukui across the water in Malie Garden.
Malie|Visit Lillie at the library. Follow Route 10 north. Look behind obstacles for the missing Stufful if you want the reward. Beat Skull by the stop and examine the sign to ride the bus up Mount Hokulani.
Hokulani|Beat Molayne if challenged. Visit Sophocles in the observatory. %s Return to Malie Garden for Guzma. Bring Electric or Flying for Golisopod.
Route 12|Leave Malie on Route 11. With Mudsdale cross rough rocks on Route 12. Take Route 13 west along the coast. Heal in Tapu Village. Follow the west road to Aether House and protect the kids. Return to the village.
Megamart|Go south onto Route 14. Follow Acerola inside. Photograph the ghosts near the moving belt, cart and dolls. Search the back room with the camera behind you. Break Mimikyu's disguise with a small attack then use Steel near Lv35.
Route 15|Return to Aether House and defeat Plumeria. Find Grimsley at the beach for Sharpedo. Smash sea rocks and ride north. Cross Route 16, Ula'ula Meadow and Route 17. Beat the guards outside Po Town.
Po Town|Crawl through hedge openings past the barricades. Inside Shady House read notes or tell the guard %s and then NO. Cross the balcony to Guzma. Use Rock or Flying near Lv39. Check the Z Crystal chest.
Nanu|Go back to Aether House. Meet Gladion at Malie harbor. Use Fairy or Fighting on Nanu's Dark team near Lv40. Fairy covers Sableye. Board the boat and fight your way back to the Aether elevator.
Aether labs|Beat Faba. Go to B2, enter Secret Lab B with Hau and read the reports. Return to the entrance floor. Defeat Faba's group to open the north exit. Follow the path past the grunts, then beat Guzma and enter the mansion.
Lusamine|Use Steel for Clefable, Electric for Milotic and Dark for Mismagius. Aim Lv43. After the fight regroup with Lillie. Get the Master Ball from Gladion and travel by boat to Seafolk Village.
Poni Wilds|Leave north. Cross the grass east to Ancient Poni Path. Meet Hapu's family for Machamp. Go south along Poni Breaker Coast to the Ruins of Hope. Shove the blocks into holes to make a path for Lillie.
Exeggutor Island|Return to Seafolk. Ask the chief to sail to the island. %s Get the other flute and return to Ancient Poni Path. Head north, past the Skull group, toward Vast Poni Canyon.
"""%(("Round up Charjabug outside. Rotate the corners of the board to make the requested lines. Ground hits Togedemaru twice over at Lv34." if ultra else "Identify the sounds in darkness. Listen for the Center, Rotom Dex, Charjabug and a Totem. Use Rock or Fire for Vikavolt at Lv30."),("Poison Jab, Bounsweet, Tapu Cocoa" if ultra else "Beat Up, Golisopod, Tapu Cocoa"),("Help the troubled Exeggutor. Use a tall one to reach the upper ledge." if ultra else "Defeat the tall Exeggutor. Wait out the rain and climb the winding path.")))+([] if ultra else seq("""
Hapu|Challenge Hapu before entering the canyon. Use Water for Mudsdale, Ice for Flygon and Grass for Gastrodon near Lv48. Physical hits raise Mudsdale's Defense so try special attacks. Let Lillie heal your party.
"""))+seq("""
Vast Poni Canyon|Use Tauros on rocks, Mudsdale on broken ground and Machamp for blocks. Cross bridges and push boulders into pits for shortcuts. Heal before the final line of trainers. Save before the trial in the narrow cave.
Dragon trial|Follow the cave to the crystal. Bring Fairy attacks around Lv%s. Kommo-o is doubly weak to Fairy. %s Climb to the altar and stand opposite Lillie. Play the flutes together.
"""%(55 if ultra else 46,"Its berry softens the first Fairy hit." if ultra else "Avoid bringing Ice alone."))+(seq("""
Necrozma|Beat fused Necrozma. In Ultra Sun use Dark, Ghost, Fire or Ground. In Ultra Moon use Dark or Ghost. Ride through the wormhole toward the white portal to Ultra Megalopolis. Save before climbing Megalo Tower.
Megalo Tower|Ultra Necrozma is Lv60 and boosts all stats. A Zoroark disguised as a Poison type can draw Psychic moves for free. Another plan is Focus Sash and Toxic, then Protect and switch. Afterward return to Seafolk Village.
Mina's trial|Beat Mina for Pink. Visit Ilima at Hau'oli Cemetery, then Mallow and Lana at Lush Jungle. Follow the captains' travel offers to Wela Volcano, Hokulani Observatory and Aether House. Return to Mina with all seven petals.
Rainbow Flower|Prepare Steel or Rock around Lv56 for Ribombee. Its berry weakens the first Fire attack. Hit the Totem quickly before it boosts again. Sail from Seafolk to Exeggutor Island. Challenge Hapu using Grass, Water and Ice.
Lanakila|Fly to Tapu Village and walk north. Beat Gladion by the lift. Cross the ice caves and approach Necrozma in the crater. Reach the Center by the summit. Before entering the League check Mahalo Trail for your mascot.
League|Aim Lv60-63. Ground or Fire for Molayne, Water for Olivia, Dark for Acerola and Electric for Kahili. Bring Ground for Hau's Raichu and cover the starter weak to yours. After credits check your home and Festival Plaza.
Rainbow Rocket|Defend Festival Plaza and return to Aether Paradise. Enter the castle in the mansion. Complete both wings using floor arrows and memory panels to open the central path. Bring Dark coverage and save before Giovanni.
""") if ultra else seq("""
Ultra Space|Enter the rift with Lillie and follow Guzma's trail. Aim Lv50. Use Steel for Clefable, Flying for Bewear and Lilligant, Electric for Milotic and Dark for Mismagius. Back at the altar save and catch Solgaleo or Lunala.
Lanakila|Return to Tapu Village. Go north, battle Gladion and ride the lift. Cross the cave, collect Ice Beam and heal at the summit. Beat Hau outside the Center. Stock Revives and Full Restores.
League|Aim Lv55-58. Try Flying for Hala, Water for Olivia, Dark for Acerola and Electric for Kahili. Against Kukui use Fighting on Snorlax, Ground on Magnezone and coverage for the starter that beats yours.
After the festival|Check in at home for an invitation to the Route 8 motel. Meet Looker and Anabel to start tracking Ultra Beasts. Take the special balls and follow Looker's sightings. Revisit any missed guardians in their ruins.
"""))
guides['sm']=alola(False)
guides['usum']=alola(True)


sources.extend([
    'https://www.thonky.com/pokemon-x-y/winding-woods',
    'https://www.thonky.com/pokemon-black-2-white-2/plasma-frigate-2',
    'https://www.thonky.com/pokemon-ultra-sun-ultra-moon/captain-mina-trial',
    'https://oraswiki.com/walkthrough/part-23/',
    'https://oraswiki.com/tms-hms/hm05-waterfall/',
    'https://bulbapedia.bulbagarden.net/wiki/Trial',
    'https://bulbapedia.bulbagarden.net/wiki/Shady_Chateau',
    'https://www.serebii.net/ultrasunultramoon/elitefour.shtml',
])
if __name__ == '__main__':
    for key,cards in guides.items():
        assert len(cards)>=23 and len(set(t for t,b in cards))==len(cards)
        assert all(t.isascii() and b.isascii() and 0<len(t)<=19 and 0<len(b)<=360 for t,b in cards)
        print(key,len(cards),max(len(b) for t,b in cards))
