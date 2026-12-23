# leaq.py VA REGEX: matching lines of every variant in en_VA.py
import sys,subprocess,re,os
from concurrent.futures import ThreadPoolExecutor
v,rx=sys.argv[1:3]; g={}; exec(open(f'/home/claude/s/en_{v}.py').read(),g)
def f(i):
    k='F%07X_%d'%(0,i); d=f'/home/claude/iblis-2r/work/{v}'
    p=f'/home/claude/v/lq_{v}_{i}'; os.makedirs(p,exist_ok=True)
    return None
W=f'/home/claude/iblis-2r/work/{v}/candidate.cpp'
for l,t in zip(g['LAB'],g['TEXTS']):
    open(W,'w').write(t); s=subprocess.run(['mm',v],capture_output=True,text=True).stdout.split('\n')
    o=subprocess.run(['fa',v,'_Emplace_reallocate' if '_Emplace_reallocate' in t else 'emplace',rx],capture_output=True,text=True).stdout.split('\n')
    print(l,'|',s[2][15:90],'|',' ;'.join(x.strip() for x in o[1:] if x)[:150])
