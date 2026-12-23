# nearall.py [N]: best plan variant for every open FreeType function, sorted by lines that differ
import sys,os,glob; sys.path.insert(0,'/root')
from bt import *
B={}
for o in glob.glob('/root/x/ft/plan/1409*.obj')+glob.glob('/root/x/ft/plan/140A*.obj'):
    b=os.path.basename(o); va=b[:9]
    if os.path.exists('/root/x/ft/done/'+va): continue
    q=score(o,va,lambda n:'sub_0000000%s@'%va in n)
    if q and (va not in B or q[0]<B[va][0]): B[va]=(q[0],q[1],b[9:-4])
for v,q in sorted(B.items(),key=lambda z:z[1])[:int(sys.argv[1])]: print(v,q,F['0x0000000'+v]['size'])
