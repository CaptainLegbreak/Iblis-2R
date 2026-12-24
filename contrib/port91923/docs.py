"""docs.py : after port.py, everything that says which build this is"""
import os,re,json,pickle,collections,sys
W='/home/claude/iblis-nw/'; X='/home/claude/work311/'; B=0x140000000; os.chdir(W); sys.path.insert(0,'tools')
rd=lambda p:open(p,encoding='utf-8').read()
def wr(p,t): open(p,'w',encoding='utf-8',newline='').write(t)
def sub(p,*R):
    t=rd(p)
    for a,b in R:
        if a not in t: print('NOT FOUND',p,a[:70]); continue
        t=t.replace(a,b)
    wr(p,t)
def between(p,a,b,new):
    t=rd(p); i=t.index(a); j=t.index(b,i+len(a)); wr(p,t[:i]+new+t[j:])
sub('AGENTS.md',("reconstructing Diablo II Resurrected build 95032 (the retail `D2R.exe` of patch 3.4)","reconstructing Diablo II Resurrected build 91923 (the unprotected Release `D2R.exe` of patch 3.1.1)"),
 ("## D2R 93847: the previous build\n\nBuild 93847 (patch 3.3)","## D2R 93847: an earlier project\n\nBuild 93847 (patch 3.3, newer than this one)"))
between('AGENTS.md','## D2R 91923 and Warcraft III','## Keep working',"""## Moved from 95032 (2026-12-23)

The project worked on build 95032 (patch 3.4, the protected retail program) until 2026-12-23 and then moved to 91923
(docs/BUILD91923.md). Every address in this repository is 91923's.

- 95 % of the verified sources matched here as well, most of them only with their addresses moved.
- A function whose 95032 version is different comes with that version's verified source as `best.cpp` (contributor chat
  `port-91923` in its history): start there. What changed is usually a member's offset, a size or a few lines.
- `refs/d2r95032/<95032 VA>.cpp` are verified 95032 sources whose function was not found here (inlined, folded or not there
  yet). Their addresses are 95032's.
- `build/r95032.json` gives each function's address in 95032. Notes and comments may still say 95032 where they tell history.

## The Debug build and Warcraft III: names

- Blizzard's Debug build of the same source keeps every assert's text, file and line. The brief's Debug section shows what it
  says about a function: its source file, its asserts with Blizzard's own names, sometimes its name. It is a hint, right about
  nine times in ten.
- `build/w3r_names.json` names functions whose code Warcraft III: Reforged shares (blz containers, PopcornFX, FMOD, Direct3D
  code). The brief shows them.
- The programs and symbol files are never in this repository, and nobody needs more than the image to match.

""")
between('AGENTS.md','- **Not targets:** the Microsoft runtime','- **EnTT template code',"""- **Not targets:** the Microsoft runtime and third-party code (grey, `middleware`). Nothing in this image is protected, blanked
  or missing: a handful of functions the survey calls `protected` or `missing` only look so (`build/protected.json`).
""")
between('AGENTS.md','- **Imports have no names in this image.**','- No source file is known',"""- **Imports have their names.** The image's import table is the game's own: declare `extern "C" __declspec(dllimport)` with the
  name the brief shows, no marker.
""")
between('README.md','Reconstruction of the C++','[Iblis-Codex](',"""Reconstruction of the C++ source code of Diablo II Resurrected build 91923 (patch 3.1.1, Reign of the Warlock), the unprotected
Release `D2R.exe` Blizzard published, byte for byte: 56,779 functions and 21.7 MB of code. It is the sequel to
""")
between('README.md','## Image\n','## What makes this build different',"""## Image

The image is **not included** in this repository. It is the Release `D2R.exe` of build 91923, unchanged:

| | |
|---|---|
| Build | 91923 (patch 3.1.1, Reign of the Warlock), configuration Release |
| Architecture | x86-64 (AMD64) |
| Image base | 0x0000000140000000 |
| Size of the file | 31,191,248 bytes |
| SHA-256 | `820f0ef2debb0cb2df0c575a84500c188bcf53839598d55782f788683c6a2a05` |
| Functions | 105,300 unwind entries → 49,005 roots, plus 7,855 leaf functions with no unwind entry |
| Compiler | MSVC 19.28 (VS2019 16.9), **LTCG** |

The project worked on build 95032 (patch 3.4) until 2026-12-23. That program is protected: its start values, resources and import
table are not in the file, and 269 functions carry anti-tamper code. 91923 has all of it in the clear, and 95 % of the verified sources
match there too. [docs/BUILD91923.md](docs/BUILD91923.md) says how it was moved.

""")
t=rd('README.md'); i=t.index('- **Missing code (now filled).**'); j=t.index('- **Library code**'); wr('README.md',t[:i]+"- **Nothing is hidden.** Unlike the protected retail program, the image holds all code, start values, resources and imports.\n"+t[j:])
t=rd('README.md'); t=re.sub(r"\| `build/missing.json` \|[^\n]*\n","",t); t=re.sub(r"\| `build/protected.json` \|[^\n]*\n","",t); wr('README.md',t)
for p in('CONTRIBUTING.md','contrib/bootstrap_cloud.sh','contrib/grind_forever.sh','get-started.sh','tools/setup.py','tools/grid.py','tools/headers.py','tools/source_tree.py','tools/survey.py','tools/common.py','Source/Include/D2Assert.h'):
    t=rd(p); t=t.replace('d2r95032.pe','d2r91923.exe').replace('build 95032','build 91923'); wr(p,t)
t=rd('contrib/CLOUD_LANE.md'); wr('contrib/CLOUD_LANE.md',"> **2026-12-23: the project moved to build 91923.** The image is now `d2r91923.exe`, the Release program, unchanged (sha256 in\n> `build/config.json`); no split archive or filling is needed. What follows about images is history.\n\n"+t)
wr('docs/BUILD91923.md',"""# Build 91923

Blizzard released D2R 91923 (patch 3.1.1) with three programs: Release (unprotected), ReleaseAntiCheat (the usual retail one) and
Debug. The Release program is this project's image since 2026-12-23. Before that it was 95032 (patch 3.4), whose protected program
has no start values, resources or import table of its own, and 269 functions with anti-tamper code. The Release program has all of
that, never changes, and can be started, so a rebuilt one can be tested.

## How the project moved

- Every function of 95032 was paired with 91923's: 49,782 of 57,637 have the same code once addresses are masked, 5,674 more have a
  changed version there. The pairs give the new address of every function, variable, constant and import a source names.
- Every address in the sources, notes and tables was moved with that map. A unit whose functions, callees or data had other
  addresses than the map said got what the image uses. Where a structure had another layout, the numbers were changed to the image's.
- Every source was then compiled and compared again. The ones that didn't match went back to the queue as attempts with the 95032
  source as their starting point; the ones whose function was not found are in `refs/d2r95032/`.
- The tree as it was for 95032 is the branch `build-95032`. Earlier versions of reworked sources (`previous<n>.cpp`) are only there.

## What the other programs give

- **ReleaseAntiCheat** is the same source: 97 % of its code blocks have the same size and unwind data.
- **Debug** inlines nothing and keeps 21,783 asserts with their text, file and line. `build/debug91923.json` has what they say about
  the functions that could be paired: source file, asserts and, where another function's assert calls it, the name. The pairing uses
  shared strings and constants, the call graph and tables that hold functions in the same order; checked against asserts of build
  93847 it is right for about 95 % of the functions, and its source file for 41 of 45 functions with a known file.

The programs themselves are never in this repository.
""")
# the Debug build's word on this image's functions, and the address in 95032
to,near,M,amb,v=pickle.load(open(X+'port/map.pkl','rb')); from common import *
F=functions(); inv={b:a for a,b in to.items()}; ch={q[0]:a for a,q in near.items()}
json.dump(dict(note="Each function's address in build 95032 (patch 3.4), the project's image until 2026-12-23. same: the code is the same once addresses are masked. changed: another version of the function.",same={va_key(b+B):va_key(a+B) for b,a in sorted(inv.items()) if va_key(b+B) in F},changed={va_key(b+B):va_key(a+B) for b,a in sorted(ch.items()) if va_key(b+B) in F}),open('build/r95032.json','w'),indent=0)
sys.path.insert(0,X); import bisect
pr=pickle.load(open(X+'link2.pkl','rb')); good,fnas,calls,lam=pickle.load(open(X+'harvest.pkl','rb')); src=lambda p:p.split('diablo2_pipeline\\')[-1].replace('\\','/')
own={}
for f,q in fnas.items():
    c=[src(x[1]) for x in q if x[1].endswith('.cpp') and 'package_cache' not in x[1]]
    if c: own[f]=collections.Counter(c).most_common(1)[0][0]
K=sorted(own)
def fileof(d):
    i=bisect.bisect_left(K,d); a=K[i-1] if i else None; b=K[i] if i<len(K) else None
    return own[d] if b==d else own[a] if a and b and own[a]==own[b] else None
GEN={'size','empty','GetStatus','get_type','Impl','IsDynamic','end','begin','memcmp','__builtin_offsetof','UnitGetPlayerInfo','GetSize','comp'}; R={}
for d,r in pr.items():
    k=va_key(r+B)
    if F.get(k,{}).get('state') in(None,'middleware') or r in(0x74FF70,0x74FB60): continue
    e={}; f=fileof(d); n=good.get(d)
    if f: e['file']=f
    if n and n[0] not in GEN: e['name']=n[0]
    a=[[l,x.replace('BC_ASSERT: ','')] for _,q,l,x in fnas.get(d,()) if f and src(q)==f]
    if a: e['asserts']=a[:40]
    if e: R[k]=e
json.dump(dict(note="What the Debug build of 91923 says about this image's functions (docs/BUILD91923.md): source file, name, asserts (line, expression). A hint, right about nine times in ten.",debug=dict(sorted(R.items()))),open('build/debug91923.json','w'),indent=0); print('debug entries',len(R))
if os.path.exists('build/r91923.json'): os.remove('build/r91923.json')
# tools that knew the second target
t=rd('tools/brief.py'); i=t.index('def r91923_section(vk):'); j=t.index('def w3r_section(vk):')
t=t[:i]+'''def r91923_section(vk):
    def table(n):
        p = os.path.join(ROOT, 'build', n)
        return json.load(open(p)) if os.path.exists(p) else {}
    e, old = table('debug91923.json').get('debug', {}).get(vk), table('r95032.json')
    out = []
    if e:
        out += ['## What the Debug build says', '', 'A good hint, right about nine times in ten:', '']
        out += ['- name: `%s`' % e['name']] if e.get('name') else []
        out += ['- source file: %s' % e['file']] if e.get('file') else []
        out += ['- its asserts, with Blizzard\\'s own names:'] if e.get('asserts') else []
        out += ['  - line %d: `%s`' % (n, x) for n, x in e.get('asserts', [])] + ['']
    if vk in old.get('changed', {}):
        out += ['Build 95032 has another version of this function (%s there). If that one was solved, `candidate.cpp` starts from it.'
                % old['changed'][vk], '']
    return out


'''+t[j:]; wr('tools/brief.py',t)
t=rd('tools/workqueue.py'); i=t.index('_SHARED = []'); j=t.index('def families():'); t=t[:i]+t[j:]; t=t.replace("(2, va not in shared())","(2, 0)"); t=re.sub(r"    Among single functions, those whose code is the same in build 91923[^\n]*\n","",t); wr('tools/workqueue.py',t)
t=rd('tools/board.py'); t=re.sub(r"_both = \[v for v in shared\(\).*?_both\)\)\)\n","",t,flags=re.S).replace(', codex_paired, shared',', codex_paired'); wr('tools/board.py',t)
for p in('tools/pair91923.py',): os.path.exists(p) and os.remove(p)
# start values come from the image itself now
t=rd('tools/start_values.py'); i=t.index('FORMAT = {'); j=t.index('cs = capstone'); k=t.index('def text(t, raw):'); l=t.index('def main():')
wr('tools/start_values.py','''"""How a variable's start value is written in source: text(type, its first bytes in the image). tools/datadefs.py uses it."""
import struct

'''+t[i:j].rstrip()+'\n\n\n'+t[k:l].rstrip()+'\n')
t=rd('tools/datadefs.py')
for a,b in(("A start value comes from build/start_values.json (the same variable in builds 93847 and 91923).","A start value comes from the image (tools/start_values.py): numbers and flags."),
 ("Not defined: variables whose start value nobody knows (the image's .data is zero-filled there), read-only data, and","Not defined: pointers and structs that don't start at zero (their value needs the address or the members), read-only data, and"),
 ("    STARTS = json.load(open(os.path.join(ROOT, 'build', 'start_values.json')))['values']\n","    img = Image(settings()['image'])\n"),
 ("        start = STARTS.get(va)\n        if x < zero and not start:\n            count['start value not in the image'] += 1\n            continue\n        k = bisect.bisect_right(all_, x)\n","""        k = bisect.bisect_right(all_, x)
        start, room = None, (all_[k] if k < len(all_) else end) - x
        if x < zero:
            t = D[va]['types'].most_common(1)[0][0].replace('const ', '')
            n = struct.calcsize(start_values.FORMAT[t]) if t in start_values.FORMAT else size_of(t) or room
            raw = img.read(x - BASE, min(n, zero - x))
            if raw.count(0) != len(raw):
                if t not in start_values.FORMAT:
                    count['start value not in the image'] += 1
                    continue
                start = dict(value=start_values.text(t, raw + bytes(8)))
"""),
 ("with a start value from builds 93847 and 91923","that start at another value than zero"),("start value not known","a pointer, array or struct that starts at another value than zero"),
 ("import argparse, bisect, collections, json, os, re, sys","import argparse, bisect, collections, json, os, re, struct, sys"),("import onetype\n","import onetype\nimport start_values\n")):
    if a not in t: print('NOT FOUND datadefs',a[:60])
    t=t.replace(a,b)
wr('tools/datadefs.py',t)
os.path.exists('build/start_values.json') and os.remove('build/start_values.json')
# nothing in this program is protected or blanked: what the detectors see are tables and arrays
j=json.load(open('build/curated_states.json')); n=len(j['functions']); j['functions']={k:v for k,v in j['functions'].items() if v['state']=='middleware'}; json.dump(j,open('build/curated_states.json','w'),indent=1); print('curated states',n,'->',len(j['functions']))
t=rd('tools/survey.py')
for a,b in(("    print('protected (Arxan): %d functions","    prot = {}      # the Release program of 91923 has no anti-tamper code; what scan() sees are tables between instructions\n    print('protected (Arxan): %d functions"),
           ("        if runs:\n            missing[s_]","        if runs and False:      # this image has all its pages: a run of zeros here is an array\n            missing[s_]")):
    if a not in t: print('NOT FOUND survey',a[:50])
    t=t.replace(a,b,1)
wr('tools/survey.py',t)
sub('STATUS.md',('build 95032','build 91923'))
