"""rej.py k n : compare saved best sources (exp/rej.json) again with today's tools; EQUAL goes to exp/rej_out.k"""
import sys,json,os
k,n=int(sys.argv[1]),int(sys.argv[2]); sys.argv=['x']
sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from common import *
import match
img=Image(settings()['image'])
o=open(f'/home/claude/exp/rej_out.{k}','w')
D={l[:9] for f in os.listdir('/home/claude/exp') if f.startswith('rej_done') for l in open('/home/claude/exp/'+f)}
for v in [x for x in json.load(open('/home/claude/exp/rej.json')) if x not in D][k::n]:
    va='0x0000000'+v
    try: r=match.run(va,f'queue/attempted/{v}/best.cpp',img,log=False); t=r['status']+' '+str(r.get('build'))+' | '+' ; '.join(r['problems'])[:220]
    except SystemExit as e: t='ERR '+str(e)[:200]
    except Exception as e: t='EXC '+repr(e)[:200]
    print(v,t.replace('\n',' '),file=o,flush=True)
