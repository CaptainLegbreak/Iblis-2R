# rely.py ROOT VA:idx ... : recompile every matched caller of each callee and list those whose match strips that argument (nothing recorded)
import sys, importlib.util, os, json, multiprocessing
s=importlib.util.spec_from_file_location('rc','/home/claude/scripts/recheck.py'); m=importlib.util.module_from_spec(s); sys.modules['rc']=m; s.loader.exec_module(m)
from common import *
img=m.img; F={int(r[0],16):r[1] for r in json.load(open('build/functions.json'))['functions']}
want=[(int(a.split(':')[0],16),int(a.split(':')[1])) for a in sys.argv[2:]]; cs={v:0 for v,_ in want}; callers={v:set() for v in cs}
for f in F:
    code=img.read(f-0x140000000,F[f])
    for o in range(len(code)-4):
        if code[o] in (0xe8,0xe9):
            t=(f+o+5+int.from_bytes(code[o+1:o+5],'little',signed=True))
            if t in callers: callers[t].add(f)
al=sorted({'%X'%c for v in callers for c in callers[v] if os.path.exists('queue/matched/%X/candidate.cpp'%c)})
with multiprocessing.get_context('fork').Pool(4) as p: res={v:r for v,r,o in p.imap_unordered(m.one,al)}
for v,i in want:
    mc=['%X'%c for c in sorted(callers[v]) if '%X'%c in res]
    print('%X:%d callers %d, matched %s, statuses %s, relying: %s'%(v,i,len(callers[v]),mc,[res[c]['status'] for c in mc],[c for c in mc if any(int(x['callee'],16)==v and x['argument']-1==i for x in res[c].get('ltcg',[]) )]), '| strips now:', sorted({(x['callee'][-9:],x['argument']-1) for c in mc for x in res[c].get('ltcg',[])}))
