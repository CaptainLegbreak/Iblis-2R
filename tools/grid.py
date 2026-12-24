#!/usr/bin/env python3
"""Rebuild docs/grid.svg, docs/index.html and the key table in README.md from the repo's own data:
build/functions.json and names.csv for every function, queue/ for what contributors have submitted and verified.

  grid.py
"""
import csv, json, math, os, re, sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, 'tools'))
from common import va_key, short

names = {}
with open(os.path.join(REPO, 'names.csv')) as f:
    for r in csv.DictReader(f):
        names[r['address']] = r
overlay = {}
for state in ('submitted', 'matched'):
    d = os.path.join(REPO, 'queue', state)
    for sub in (os.listdir(d) if os.path.isdir(d) else []):
        if not os.path.isdir(os.path.join(d, sub)):
            continue
        rp = os.path.join(d, sub, 'result.json')
        res = json.load(open(rp)) if os.path.exists(rp) else {}
        for va in res.get('functions_verified') or [va_key(sub)]:
            overlay[va_key(va)] = ('reconstructed' if state == 'matched' else 'submitted',
                                   'queue/%s/%s/candidate.cpp' % (state, sub))
# being attempted now, or attempted and released (open again, with the closest source so far)
for sub in (os.listdir(os.path.join(REPO, 'queue', 'attempted')) if os.path.isdir(os.path.join(REPO, 'queue', 'attempted')) else []):
    if sub.startswith('.'):
        continue
    best = 'queue/attempted/%s/best.cpp' % sub
    overlay.setdefault(va_key(sub), ('attempted', best if os.path.exists(os.path.join(REPO, best)) else ''))
for f in (os.listdir(os.path.join(REPO, 'queue', 'claimed')) if os.path.isdir(os.path.join(REPO, 'queue', 'claimed')) else []):
    if f.endswith('.json'):
        k = va_key(f[:-5])
        if overlay.get(k, ('',))[0] not in ('reconstructed', 'submitted'):
            overlay[k] = ('claimed', overlay.get(k, ('', ''))[1])
DATA = []   # [va, size, state, name, name_source, module, file]
for e in json.load(open(os.path.join(REPO, 'build', 'functions.json')))['functions']:
    va, size, state = e[0], e[1], e[2]
    r = names.get(va, {})
    link = r.get('file', '')
    if va in overlay and state not in ('middleware', 'protected', 'missing'):
        state, link = overlay[va][0], overlay[va][1] or link
    DATA.append([va, size, state, r.get('name', 'sub_' + va[2:]), r.get('source', 'placeholder'), r.get('module', ''), link]
                + ([r['note'][:120]] if r.get('note') else []))

# state, short label, what it means, colour
STATES = [
    ['reconstructed', 'Reconstructed', 'verified: source that compiles to the original bytes', '#39d353'],
    ['submitted', 'Submitted', 'matched by a contributor, awaiting verification', '#e3b341'],
    ['claimed', 'Being attempted', 'claimed by an agent right now', '#f0883e'],
    ['attempted', 'Attempted', 'tried and released; open again, starting from the closest source so far', '#d2a8ff'],
    ['named', 'Named', 'source file known and function named', '#58a6ff'],
    ['named_unfiled', 'Named, no file', 'function named (Iblis-Codex pair or curated), source file not identified yet', '#39c5cf'],
    ['stub', 'Located', 'source file known, placeholder name', '#a371f7'],
    ['unattributed', 'Unknown', 'no source file or name yet', '#f85149'],
    ['middleware', 'Library', 'library code, not a target: the Microsoft C/C++ runtime and third-party code (FMOD, Granny, '
                              "bgs-sdk, Botan, NVIDIA NGX, bsNetwork)", '#6e7681'],
    ['missing', 'Missing', 'on a code page that is all zeros in the image: not a target', '#000000'],
    ['protected', 'Arxan', 'anti-tamper code woven in after compiling: not a target', '#30363d'],
]
COLOUR = {s[0]: s[3] for s in STATES}
count = {s[0]: sum(1 for d in DATA if d[2] == s[0]) for s in STATES}
nbytes = {s[0]: sum(d[1] for d in DATA if d[2] == s[0]) for s in STATES}
total_bytes = sum(nbytes.values())

# ---------- static SVG: one rect per same-colour run in a row, a gap pattern on top, key underneath ----------
COLS, CELL, GAP = 290, 4, 0  # no gaps: a gap pattern moires when GitHub scales the image
P = CELL + GAP
rows = math.ceil(len(DATA) / COLS)
gw, gh = COLS * P - GAP, rows * P - GAP
key_h = 22 * math.ceil(len(STATES) / 2) + 34
W, H = gw, gh + key_h
svg = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" '
       f'font-family="ui-monospace,Menlo,Consolas,monospace" font-size="12" shape-rendering="crispEdges">',
       f'<rect width="{W}" height="{H}" fill="#0d1117"/>']
for r in range(rows):
    row = DATA[r * COLS:(r + 1) * COLS]
    c = 0
    while c < len(row):
        st = row[c][2]
        e = c
        while e + 1 < len(row) and row[e + 1][2] == st:
            e += 1
        svg.append(f'<rect x="{c * P}" y="{r * P}" width="{(e - c + 1) * P - GAP}" height="{CELL}" fill="{COLOUR[st]}"/>')
        c = e + 1
y0 = gh + 24
for i, (st, label, _, col) in enumerate(STATES):
    x, y = (i % 2) * (W // 2) + 4, y0 + (i // 2) * 22
    svg.append(f'<rect x="{x}" y="{y - 10}" width="12" height="12" rx="2" fill="{col}"/>')
    svg.append(f'<text x="{x + 18}" y="{y}" fill="#e6edf3">{label} '
               f'<tspan fill="#8b949e">{count[st]:,} functions, {nbytes[st] / total_bytes * 100:.1f}% of code</tspan></text>')
svg.append('</svg>')
open(os.path.join(REPO, 'docs/grid.svg'), 'w').write(''.join(svg))

# ---------- interactive page ----------
html = r'''<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Iblis 2R Grid</title>
<style>
:root{--bg:#0d1117;--panel:#161b22;--line:#30363d;--fg:#e6edf3;--dim:#8b949e;--acc:#58a6ff}
@media (prefers-color-scheme: light){:root:not([data-theme="dark"]){--bg:#fff;--panel:#f6f8fa;--line:#d0d7de;--fg:#1f2328;--dim:#59636e;--acc:#0969da}}
:root[data-theme="light"]{--bg:#fff;--panel:#f6f8fa;--line:#d0d7de;--fg:#1f2328;--dim:#59636e;--acc:#0969da}
:root[data-theme="dark"]{--bg:#0d1117;--panel:#161b22;--line:#30363d;--fg:#e6edf3;--dim:#8b949e;--acc:#58a6ff}
*{box-sizing:border-box}html,body{margin:0;background:var(--bg);color:var(--fg)}
body{font:13px/1.45 ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;padding:16px;max-width:1400px;margin:0 auto}
h1{font-size:16px;margin:0 0 4px}h2{font-size:13px;margin:0 0 8px;color:var(--dim);font-weight:normal;text-transform:uppercase;letter-spacing:.06em}
#sub{color:var(--dim);margin-bottom:12px}
#bar{height:10px;background:var(--panel);border:1px solid var(--line);border-radius:5px;overflow:hidden;display:flex;margin-bottom:12px}#bar div{height:100%}
#ctl{display:flex;flex-wrap:wrap;gap:8px;margin-bottom:10px}
input,select,button{font:inherit;background:var(--panel);color:var(--fg);border:1px solid var(--line);border-radius:6px;padding:6px 9px;min-width:0}
input{flex:1 1 220px}select{flex:0 1 200px}button{cursor:pointer}
#key{border:1px solid var(--line);border-radius:8px;background:var(--panel);padding:10px 12px;margin-bottom:12px}
#key .rows{display:grid;grid-template-columns:repeat(auto-fill,minmax(300px,1fr));gap:6px 16px}
.k{display:grid;grid-template-columns:14px 1fr;gap:4px 8px;align-items:start;cursor:pointer;user-select:none;padding:4px;border-radius:6px}
.k:hover{background:var(--bg)}.k.off{opacity:.35}
.k i{width:14px;height:14px;border-radius:3px;margin-top:2px}.k b{font-weight:600}.k small{grid-column:2;color:var(--dim)}
#key .hint{color:var(--dim);margin-top:6px;font-size:12px}
#wrap{position:relative}canvas{display:block;width:100%;touch-action:manipulation;cursor:crosshair;image-rendering:pixelated}
#tip{position:fixed;pointer-events:none;background:var(--panel);border:1px solid var(--line);border-radius:6px;padding:6px 9px;display:none;white-space:pre;z-index:5;max-width:min(90vw,520px);overflow:hidden;text-overflow:ellipsis}
#info{margin-top:12px;padding:10px 12px;border:1px solid var(--line);border-radius:8px;background:var(--panel);min-height:44px;color:var(--dim);overflow-wrap:anywhere}
#info b{color:var(--fg)}#info a{color:var(--acc)}#count{color:var(--dim);align-self:center}
</style></head><body>
<h1>Iblis 2R &middot; Diablo II Resurrected build 91923 (x64)</h1>
<div id="sub"></div>
<div id="bar"></div>
<div id="key"><h2>Key</h2><div class="rows" id="keyrows"></div>
<div class="hint">One cell per function, in address order. Click a key entry to hide or show that state.</div></div>
<div id="ctl"><input id="q" placeholder="search address, name or file" autocomplete="off"><select id="m"><option value="">all modules</option></select><button id="th" title="toggle light/dark">&#9680;</button><span id="count"></span></div>
<div id="wrap"><canvas id="c"></canvas></div>
<div id="tip"></div>
<div id="info">Hover or tap a cell to see its function; click opens its source file.</div>
<script>
const STATES=__STATES__;
const DATA=__DATA__;
const REPO="https://github.com/CaptainLegbreak/Iblis-2R/blob/main/";
const COLOUR={},LABEL={};STATES.forEach(s=>{COLOUR[s[0]]=s[3];LABEL[s[0]]=s[1]});
const fmt=n=>n.toLocaleString();
const totalBytes=DATA.reduce((a,d)=>a+d[1],0);
const off=new Set();let shown=null;

/* key */
const keyRows=document.getElementById("keyrows");
STATES.forEach(s=>{
  const n=DATA.filter(d=>d[2]===s[0]),b=n.reduce((a,d)=>a+d[1],0);
  const el=document.createElement("div");el.className="k";
  el.innerHTML='<i style="background:'+s[3]+'"></i><span><b>'+s[1]+'</b> &middot; '+fmt(n.length)+' functions &middot; '+(b/totalBytes*100).toFixed(1)+'% of code</span><small>'+s[2]+'</small>';
  el.onclick=()=>{off.has(s[0])?(off.delete(s[0]),el.classList.remove("off")):(off.add(s[0]),el.classList.add("off"));draw()};
  keyRows.appendChild(el);
});

/* progress bar + subtitle */
const bar=document.getElementById("bar");
STATES.forEach(s=>{const b=DATA.filter(d=>d[2]===s[0]).reduce((a,d)=>a+d[1],0);if(!b)return;
  const e=document.createElement("div");e.style.width=(b/totalBytes*100)+"%";e.style.background=s[3];e.title=s[1]+": "+fmt(b)+" bytes";bar.appendChild(e)});
const rec=DATA.filter(d=>d[2]==="reconstructed").reduce((a,d)=>a+d[1],0);
const named=DATA.filter(d=>d[4]!=="placeholder").length,filed=DATA.filter(d=>d[6]).length;
document.getElementById("sub").textContent=fmt(DATA.length)+" functions · "+fmt(totalBytes)+" bytes of code · reconstructed "+(rec/totalBytes*100).toFixed(2)+"% · named "+fmt(named)+" · source file known "+fmt(filed);

/* modules */
const mEl=document.getElementById("m");[...new Set(DATA.map(d=>d[5]).filter(Boolean))].sort().forEach(m=>{const o=document.createElement("option");o.value=o.textContent=m;mEl.appendChild(o)});

/* canvas */
const cv=document.getElementById("c"),ctx=cv.getContext("2d"),tip=document.getElementById("tip"),info=document.getElementById("info");
let cols,cell,P;
function layout(){const w=cv.parentElement.clientWidth;cell=w>900?4:3;P=cell+1;cols=Math.max(50,Math.floor((w+1)/P));
  const rows=Math.ceil(DATA.length/cols);cv.width=cols*P;cv.height=rows*P;cv.style.height=(cv.height*w/cv.width)+"px";draw()}
function draw(){ctx.fillStyle=getComputedStyle(document.body).backgroundColor;ctx.fillRect(0,0,cv.width,cv.height);
  for(let i=0;i<DATA.length;i++){const d=DATA[i];if(off.has(d[2])||(shown&&!shown[i]))continue;
    ctx.fillStyle=COLOUR[d[2]];ctx.fillRect((i%cols)*P,Math.floor(i/cols)*P,cell,cell)}}
function filt(){const q=document.getElementById("q").value.trim().toLowerCase(),m=mEl.value;
  shown=(q||m)?DATA.map(d=>(!m||d[5]===m)&&(!q||d[0].toLowerCase().includes(q)||d[3].toLowerCase().includes(q)||d[6].toLowerCase().includes(q)||(d[7]||"").toLowerCase().includes(q))):null;
  document.getElementById("count").textContent=shown?fmt(shown.filter(Boolean).length)+" match":"";draw()}
function at(e){const r=cv.getBoundingClientRect(),x=(e.clientX-r.left)*cv.width/r.width,y=(e.clientY-r.top)*cv.height/r.height;
  const c=Math.floor(x/P),i=Math.floor(y/P)*cols+c;return c<cols&&i>=0&&i<DATA.length?i:-1}
function show(d){const link=d[6]&&d[2]!=="middleware";
  info.innerHTML="<b>"+d[0]+"</b> "+d[3]+" · "+fmt(d[1])+" bytes · <b style=\"color:"+COLOUR[d[2]]+"\">"+LABEL[d[2]]+"</b>"+(d[5]?" · "+d[5]:"")+
    (d[6]?" · "+(link?"<a href=\""+REPO+d[6]+"\" target=\"_blank\">"+d[6]+"</a>":d[6]):"")+
    (d[7]?"<br><i>hint: "+d[7].replace(/</g,"&lt;")+"</i>":"")}
cv.addEventListener("mousemove",e=>{const i=at(e);if(i<0){tip.style.display="none";return}const d=DATA[i];
  tip.textContent=d[0]+"  "+d[3]+"\n"+LABEL[d[2]]+(d[5]?" · "+d[5]:"");tip.style.display="block";
  tip.style.left=Math.min(e.clientX+12,innerWidth-tip.offsetWidth-8)+"px";tip.style.top=Math.min(e.clientY+12,innerHeight-tip.offsetHeight-8)+"px";show(d)});
cv.addEventListener("mouseleave",()=>tip.style.display="none");
cv.addEventListener("click",e=>{const i=at(e);if(i<0)return;const d=DATA[i];show(d);
  if(d[6]&&d[2]!=="middleware"&&d[2]!=="protected"&&d[2]!=="missing"&&!("ontouchstart" in window))window.open(REPO+d[6],"_blank")});
document.getElementById("q").addEventListener("input",filt);mEl.addEventListener("change",filt);
document.getElementById("th").onclick=()=>{const r=document.documentElement;r.setAttribute("data-theme",r.getAttribute("data-theme")==="light"?"dark":"light");draw()};
addEventListener("resize",layout);layout();
</script></body></html>'''
html = html.replace('__STATES__', json.dumps(STATES)).replace('__DATA__', json.dumps(DATA, separators=(',', ':')))
open(os.path.join(REPO, 'docs/index.html'), 'w').write(html)

readme = os.path.join(REPO, 'README.md')
rows = ['| Colour | State | Meaning | Functions | Share of code |', '|---|---|---|---:|---:|']
for st, label, meaning, col in STATES:
    if not count[st] and st in ('missing', 'protected', 'named'):
        continue        # nothing in this image is in that state
    rows.append('| ![%s](docs/key/%s.svg) | %s | %s | %s | %.1f %% |' % (col, col[1:], label, meaning[0].upper() + meaning[1:],
                                                                         format(count[st], ','), nbytes[st] / total_bytes * 100))
    sw = os.path.join(REPO, 'docs', 'key', col[1:] + '.svg')
    if not os.path.exists(sw):
        open(sw, 'w').write('<svg xmlns="http://www.w3.org/2000/svg" width="14" height="14"><rect width="14" height="14" rx="3" fill="%s"/></svg>' % col)
text = open(readme).read()
text = re.sub(r'<!-- key:start -->.*?<!-- key:end -->', '<!-- key:start -->\n' + '\n'.join(rows) + '\n<!-- key:end -->', text, flags=re.S)
open(readme, 'w').write(text)
print(f"grid.svg {os.path.getsize(os.path.join(REPO, 'docs/grid.svg')):,} bytes, "
      f"index.html {os.path.getsize(os.path.join(REPO, 'docs/index.html')):,} bytes")
for s in STATES:
    print(f"  {s[1]:16} {count[s[0]]:>7,}  {nbytes[s[0]] / total_bytes * 100:5.1f}% of code")
