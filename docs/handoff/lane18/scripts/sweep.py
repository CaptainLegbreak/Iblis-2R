#!/usr/bin/env python3
"""sweep.py LIST K N SECS: worker K of N over the VAs in LIST (column 2 or 1), skipping ones done in pw/log.txt"""
import sys,os
sys.argv,a=[sys.argv[0]],sys.argv
import perm
L=[l.split()[-1] if len(l.split())<3 else l.split()[1] for l in open(a[1]) if l.strip()]
k,n,secs=int(a[2]),int(a[3]),float(a[4])
def say(*x):
    s=' '.join(str(y) for y in x); print(s,flush=True); open(perm.PW+'/log.txt','a').write(s+'\n')
os.nice(5)
for i,v in enumerate(L):
    if i%n!=k: continue
    if any(os.path.exists('queue/%s/%s'%(q,v)) for q in ('matched','submitted')) or os.path.exists('queue/claimed/%s.json'%v): continue
    if os.path.exists('/home/claude/pw/STOP'): break
    try: (perm.quick if len(a)>5 else perm.climb)('0x%016X'%int(v,16),secs,say)
    except Exception as e: say(v,'CRASH',repr(e)[:200])
print('SWEEP DONE',k)
