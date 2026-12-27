"""sub.py <chat> va...: claim what finish.py found EQUAL, compare for the record, submit."""
import sys,subprocess,os,shutil
R='/home/claude/iblis-2r'; chat=sys.argv[1]; vs=sys.argv[2:]
def sh(*a):
    r=subprocess.run(['python3',*a],cwd=R,capture_output=True,text=True); return r.stdout+r.stderr
for v in vs: subprocess.run(['python3','/home/claude/s/rfd/tidy.py',v],cwd='/home/claude/s/rfd')
import refused
for v in list(vs):
    f=f'/home/claude/s/rfd/fin/{v}.cpp'
    if os.path.exists(f):
        t=open(f).read(); t2=t.replace('_mm_mfence();',';'); t2!=t and open(f,'w').write(t2); b=[x for x in refused.check(t2) if x!='volatile' or '_Interlocked' not in t2]
        if b: print('REFUSED FORM',v,b); vs.remove(v)
import clean
from multiprocessing import Pool
def _cl(v):
    try: return v,clean.clean(f'/home/claude/s/rfd/fin/{v}.cpp',v,False)
    except Exception as e: return v,repr(e)
with Pool(3) as P:
    for v,k in P.map(_cl,vs,chunksize=1):
        if k is not True: print('W4 LEFT',v,k); vs.remove(v); open('/home/claude/s/rfd/w4left.txt','a').write(v+'\n')
subprocess.run(['git','pull','-q','--rebase'],cwd=R)
for i in range(0,len(vs),25):
    b=vs[i:i+25]; print(sh('tools/claim.py','--chat',chat,'--va',*['0x'+v for v in b])[-600:])
    ok=[]
    for v in b:
        d=f'{R}/work/0x{v.zfill(16)}'
        if not os.path.isdir(d):
            c=[x for x in os.listdir(R+'/work') if x.upper().endswith(v)]
            if not c and os.path.exists(f'{R}/queue/claimed/{v}.json'): os.makedirs(f'{R}/work/{v}'); c=[v]
            if not c: print(v,'not held'); continue
            d=f'{R}/work/{c[0]}'
        shutil.copy(f'/home/claude/s/rfd/fin/{v}.cpp',d+'/candidate.cpp')
        o=sh('tools/match.py','0x'+v)
        import re
        for a,b in re.findall(r'import (\w+), but the original uses \w+\.dll!(\w+)',o):
            c=d+'/candidate.cpp'; t=open(c).read(); open(c,'w').write(re.sub(r'\b'+a+r'\b',b,t)); o=sh('tools/match.py','0x'+v)
        if '\nEQUAL' in '\n'+o: ok.append('0x'+v)
        else: print(v,o[:300])
    if ok: print(sh('tools/submit.py','--chat',chat,*ok)[-900:])

import json
