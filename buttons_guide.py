"""Build the small self-contained controls reference. Run within work/aipi."""
from pathlib import Path
from html import escape
from itertools import groupby
import re
o=Path('../../outputs')
md=Path('AIPI-Buttons.md').read_text()
(o/'AIPI-Buttons.md').write_text(md)
def inline(s):
 return re.sub(r'\*\*(.*?)\*\*', r'<strong>\1</strong>',escape(s))
def kind(s):
 if not s:return 'blank'
 if s.startswith('|'):return 'table'
 if s.startswith('- '):return 'ul'
 if re.match(r'^\d+\. ',s):return 'ol'
 if s.startswith('#'):return 'h'
 return 'p'
out=['''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Field Dex · AIPI Lite buttons</title><style>
:root{color-scheme:dark;--sun:#ffda75;--aqua:#7decdc;--base:#0c1928;--line:#334961}
*{box-sizing:border-box}body{margin:0 auto;padding:0 18px 50px;background:var(--base);max-width:860px;color:#eff4ff;font:16px/1.55 system-ui,sans-serif}
header{padding-top:26px;border-top:7px solid #ff6267;color:var(--aqua);font:700 14px monospace;letter-spacing:.14em}
nav{display:flex;flex-wrap:wrap;gap:8px;margin-top:20px}a{color:var(--aqua);padding:6px 10px;text-decoration:none;border-radius:6px;border:1px solid var(--line)}a:focus,a:hover{color:var(--base);background:var(--sun)}
h1{font-size:clamp(1.8rem,5vw,2.65rem);line-height:1.14;margin-top:16px}h2{margin:38px 0 8px;color:var(--sun);line-height:1.15}li{margin-bottom:10px}ul,ol{padding-left:21px}strong{color:var(--sun)}
table{border-collapse:collapse;width:100%;margin-bottom:24px}td,th{border-bottom:1px solid var(--line);vertical-align:top;text-align:left;padding:10px 8px}th{background:#20364f}th:nth-child(2){color:var(--aqua)}th:nth-child(3){color:var(--sun)}tr:nth-child(even){background:#14273a}
td:first-child{font-weight:700}tfoot{font-weight:400}thead th{position:sticky;top:0}
@media(max-width:610px){table,tbody,tr,td{display:block}thead{position:absolute;clip-path:inset(100%)}tr{border:1px solid var(--line);border-radius:8px;padding:10px;margin-top:10px}td{background:none;border:none;padding:3px 0}td:first-child{color:#fff;margin-bottom:4px}td:not(:first-child){display:grid;grid-template-columns:55px auto}td:not(:first-child)::before{content:attr(data-key);font:bold 14px/1.7 monospace;color:var(--aqua)}td:nth-child(3)::before{color:var(--sun)}td:nth-child(4)::before{color:#c2cede}}
@media print{body{color:black;background:white;font-size:11pt}tr{break-inside:avoid}h2{break-after:avoid}nav{display:none}th,td,strong,h2,header{color:black!important;background:white!important}}
</style><header>TELENDA LABS　/　TRAINER PARK</header>''']
tabs=['Start','Dex','Games','Hatch Lab','Garden','PC','Walk','Steps','Settings']
n=0;count=0
for k,grp in groupby(md.splitlines(),key=kind):
 lines=list(grp)
 if k=='blank':continue
 if k=='table':
  count+=1
  cols=[s.strip() for s in lines[0].strip('|').split('|')]
  out.append('<table><thead><tr>'+''.join('<th scope="col">'+inline(c)+'</th>' for c in cols)+'</tr></thead><tbody>')
  for line in lines[2:]:
   row=[s.strip() for s in line.strip('|').split('|')]
   assert len(row)==len(cols)
   out.append('<tr>'+''.join('<td data-key="'+['','L','R','More'][i]+'">'+inline(v)+'</td>' for i,v in enumerate(row))+'</tr>')
  out.append('</tbody></table>')
 elif k=='h':
  line=lines[0]
  if line.startswith('##'):
   out.append(f'<h2 id="s{n}">'+inline(line[3:])+'</h2>');n+=1
  else:
   out.append('<h1>'+inline(line[2:])+'</h1><nav aria-label="Jump to">'+''.join(f'<a href="#s{i}">{tab}</a>' for i,tab in enumerate(tabs))+'</nav>')
 elif k in ('ol','ul'):
  out.append('<'+k+'>'+''.join('<li>'+inline(line.split(' ',1)[1])+'</li>' for line in lines)+'</'+k+'>')
 else:out.extend('<p>'+inline(line)+'</p>' for line in lines)
assert n==len(tabs) and count==2
out.append('</html>')
(o/'AIPI-Buttons.html').write_text('\n'.join(out))
