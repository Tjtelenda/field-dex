# checkpoint name / suggested next objective. The player chooses the last completed step.
paths=[
'Pewter:Route 3 and Mt Moon|Cerulean:Help Bill / get cut|Vermilion:Rock Tunnel east|Celadon:Rocket base / tower|Fuchsia:Surf / Silph Co|Saffron:Surf to Cinnabar|Cinnabar:Viridian Gym|Viridian:Route 22 and League',
'Violet:Union Cave / Azalea|Azalea:Ilex Forest to city|Goldenrod:Squirtbottle R36|Ecruteak:Olivine lighthouse|Cianwood:Return medicine|Olivine:Lake of Rage north|Mahogany:Radio Tower rescue|Blackthorn:Dragon den / League',
'Rustboro:Save Peeko on R116|Dewford:Letter / Slateport|Mauville:Smash rocks R111|Fallarbor:R114 Meteor Falls|Lavaridge:Go to Petalburg|Petalburg:Get Surf / R118 east|Fortree:Mt Pyre via R122|Mossdeep:Steven / Dive R128|Sootopolis:Ever Grande League',
'Oreburgh:Floaroma via R204|Eterna:Galactic building|Veilstone:Warehouse / R214|Pastoria:Chase grunt to R213|Hearthome:Canalave via R218|Canalave:Library then lakes|Snowpoint:Lake Acuity / HQ|Sunyshore:Surf north R223',
'Oreburgh:Floaroma via R204|Eterna:Galactic building|Hearthome:Route 209 east|Veilstone:Route 214 south|Pastoria:Chase grunt east|Canalave:Library then lakes|Snowpoint:Lake Acuity / HQ|Sunyshore:Surf north R223',
'Striaton:Dreamyard / Route 3|Nacrene:Pinwheel Forest|Castelia:Route 4 north|Nimbasa:Route 5 bridge|Driftveil:Route 6 and cave|Mistralton:Twist Mountain|Icirrus:Dragonspiral Tower|Opelucid:Route 10 / League',
'Aspertia:Route 20 / Virbank|Virbank:Studio then harbor|Castelia:Route 4 north|Nimbasa:Route 5 bridge|Driftveil:PWT then Route 6|Mistralton:Fly to Lentimas|Opelucid:Plasma / Humilau|Humilau:Route 22 / frigate',
'Santalune:Route 4 north|Cyllage:Route 10 north|Shalour:Mastery / Route 12|Coumarine:Route 13 power plant|Lumiose:Route 14 north|Laverre:Ball factory|Anistar:Flare in Lumiose|Snowbelle:Route 21 / League',
'Melemele:Boat to Akala|Akala:Go to Aether|Ulaula:Aether Paradise|Poni:Mount Lanakila',
'Turffield:Route 5 east|Hulbury:Eat / return mine 2|Motostoke:Wild Area north|Stow on Side:Mural / Glimwood|Ballonlea:Hammerlocke Route 7|Circhester:Route 9 south|Spikemuth:Hammerlocke Gym|Hammerlocke:Train to Wyndon',
'Kleavor:Crimson Mirelands|Lilligant:Cobalt Coastlands|Arcanine:Coronet Highlands|Electrode:Alabaster Icelands|Avalugg:Return to village',
'Cortondo:Artazon east|Artazon:Levincia east|Levincia:Cascarrafa west|Cascarrafa:Medali north|Medali:Montenevera north|Montenevera:Glaseado Mountain|Glaseado:Alfornada southwest|Alfornada:League at Mesagoza',
]
paths.append(paths[2].replace('Steven / Dive R128','Space Center / Dive'))
paths.append(paths[0].replace('Help Bill / get cut','Bill / SS Anne').replace('Surf / Silph Co','Sea skim / Silph Co'))
paths.append(paths[0].replace('Viridian Gym','Islands / Viridian'))
paths.append(paths[2].replace('Steven / Dive R128','Get Dive / R128'))
groups={0:[1,2,3,44,45,46],1:[4,5,6,15,16],2:[7,8],3:[12,13,37,38],4:[14],5:[17,18],6:[21,22],7:[23,24],8:[27,28,29,30],9:[33,34],10:[39],11:[40,41],12:[9],13:[31,32],14:[10,11],15:[25,26]}
games={n:g for g,ids in groups.items() for n in ids}
