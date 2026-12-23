"""area.py LO HI [max size]: open functions in an address range with size, tries, closest solved one from near.txt"""
import sys,os
a=sys.argv[1:]; sys.argv=['x']
sys.path.insert(0,'/home/claude/iblis-2r/tools'); os.chdir('/home/claude/iblis-2r')
from workqueue import *
rows=open_functions({'min_size':20,'max_size':int(a[2]) if len(a)>2 else 3000},'2r-l18v')
N={}
for l in open('/home/claude/exp/near.txt'):
    p=l.split()
    if len(p)>2: N[p[1]]=(p[0],p[2])
AT=set(os.listdir('queue/attempted')); CL=set(x[:-5] for x in os.listdir('queue/claimed')); M=set(os.listdir('queue/matched'))|set(os.listdir('queue/submitted'))
R=[(int(va,16),s) for s,va,r,n in rows if int(a[0],16)<=int(va,16)<int(a[1],16)]
print(len(R),sum(s for _,s in R))
for v,s in sorted(R):
    x='%09X'%v
    if x in CL or x in M: continue
    print(x,s,'A' if x in AT else '-',*N.get(x,('','')))
