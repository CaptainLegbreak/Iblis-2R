"""fresh.py lo hi : open functions nobody tried whose direct callees are all matched or declared; prints size, va, calls, nearby matched share"""
import sys,os
lo,hi=int(sys.argv[1]),int(sys.argv[2]); sys.argv=['x']
sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
from workqueue import *
rows=open_functions({'min_size':lo,'max_size':hi},'2r-l18v')
M=set(os.listdir('queue/matched'))|set(os.listdir('queue/submitted'))
AT=set(os.listdir('queue/attempted')); CL=set(x[:-5] for x in os.listdir('queue/claimed'))
import bisect
ma=sorted(int(x,16) for x in M if len(x)==9)
out=[]
for size,va,r,att in rows:
    s=va[-9:].upper(); v=int(va,16)
    if att or s in AT or s in CL: continue
    if 0x141540000<=v<0x1416B0000 or v<0x140025000: continue
    un=0;nc=0;ind=0;imp=0;fl=0
    try: I=list(dis(va))
    except Exception: continue
    for i in I:
        if i.mnemonic=='call' or (i.mnemonic=='jmp' and i.op_str.startswith('0x') and not v<=int(i.op_str,16)<v+size):
            nc+=1
            if i.op_str.startswith('0x'):
                if '%09X'%int(i.op_str,16) not in M: un+=1
            else: ind+=1
        if 'xmm' in i.op_str: fl+=1
    k=bisect.bisect(ma,v); near=sum(1 for x in ma[max(0,k-10):k+10] if abs(x-v)<0x3000)
    out.append((un,size,s,nc,ind,fl,near))
out.sort()
open('/home/claude/exp/fresh.txt','w').write('\n'.join(' '.join(map(str,o)) for o in out))
from collections import Counter
print(len(out),Counter(o[0] for o in out).most_common(6))
for o in out[:60]: print(*o)
