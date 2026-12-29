"""After running growth_test.c, update companion route tables from firmware values."""
from pathlib import Path
import csv
out=Path('../../outputs')
p=out/'Field-Kit-Growth.csv'
rows=list(csv.DictReader(p.open(encoding='utf-8-sig')))
assert len(rows)==462
stone={}
for f in csv.reader(open('private/stone-branches.tsv'),delimiter='\t'):
 n,name,to,target,item,xp,area,phase,games,bond,steps=f
 assert not int(steps) and not int(bond)
 assert phase in ('0','1') and games in ('0','3')
 stone[(name,target)]=f
mapped={(r['From'],r['To']) for r in rows if r['Token'].endswith(' stone')}
assert len(stone)==47 and set(stone)==mapped,(set(stone)-mapped,mapped-set(stone))
for r in rows:
 k=(r['From'],r['To'])
 r['Stone Case']=''
 if k not in stone:continue
 _,_,_,_,item,xp,_,phase,games,_,_=stone[k]
 assert r['Token']==item and r['Level']=='5' and r['Minutes']=='30' and r['Partner rounds']==games
 assert r['Game time']==('day' if int(phase) else '')
 r['Coins']='0'
 r['Stone Case']='Prestige 1 or above'
with p.open('w',encoding='utf-8-sig',newline='') as dst:
 writer=csv.DictWriter(dst,fieldnames=list(rows[0]))
 writer.writeheader();writer.writerows(rows)
guide="""# Trainer Park • Stone Case

**Prestige 1** opens the case permanently for this trainer. It covers 47 evolution routes across 11 stones. Each use costs zero coins. There are no charges to refill. Existing evolutions and raised stars stay in your collection. Other items retain their previous costs.

## Get the case

Complete the eight contracts in each of the six games to earn all eight League badges. Open Trainer Park → Contracts, press L until you reach the badge card, then press R for Prestige and R again to confirm. L cancels on the confirmation screen. Prestige starts a new contract season. The case stays open in subsequent seasons.

## Check an evolution

1. Visit the resident in Habitat Park. In Care, choose Inspect, then use L to page through the possible evolutions. Each stone route shows the required stone, the Prestige 1 lock and the remaining XP. R returns.
2. All stone routes require **level 5 or higher**, **30 growth minutes** since arrival or last evolution, and at least **25/100** in food, play and rest. The resident must be home, out of the PC and off the watch. If the destination habitat differs from its current one, it needs a free seat.
3. Open Evolution, choose the branch with L, then press R to review. Press R again to evolve or L to cancel. The case never triggers an automatic evolution.

The XP column gives total companion XP required to reach level 5 from level 1. The last column lists any additional condition. Daytime follows the in-game clock, alternating 30-minute day and night periods. Partner rounds are credited games with that individual. The handheld's local rules apply across game editions.

| From | To | Stone | XP | Destination | Also needed |
|---|---|---|---:|---|---|
"""
for n,name,to,target,item,xp,area,phase,games,bond,steps in sorted(stone.values(),key=lambda f:(f[4],int(f[0]))):
 extra='Daytime' if int(phase) else '3 partner rounds' if int(games) else '—'
 guide+=f'| {name} | {target} | {item.title()} | {xp} | {area} | {extra} |\n'
(out/'Stone-Case.md').write_text(guide)
print('Checked 462 mappings, 47 stone branches, 11 stones, 0 coins')
