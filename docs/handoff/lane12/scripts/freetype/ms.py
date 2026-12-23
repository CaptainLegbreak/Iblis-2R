# ms.py : every plan source with memset spelled by address again as the intrinsic; best score per function
import sys,glob,re,os; sys.path.insert(0,'/root')
from bt import *
V=[]
for p in glob.glob('/root/x/ft/plan/1409*.cpp')+glob.glob('/root/x/ft/plan/140A*.cpp')+glob.glob('/root/x/ft/plan/1414*.cpp'):
    va=os.path.basename(p)[:9]; t=open(p).read()
    if 'sub_0000000141571240' not in t or os.path.exists('/root/x/ft/done/'+va): continue
    t=re.sub(r'(// memset\n)?[^\n]*sub_0000000141571240\([^\n]*\);\s+// 0x0*141571240\n','extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);\n',t,1).replace('sub_0000000141571240','memset')
    q='/root/x/ft/probe/ms_'+os.path.basename(p); open(q,'w').write(t); V.append((va,q))
R=compile_units([q for _,q in V]); B={}
for va,q in V:
    if not R[q]: B.setdefault(va,[]).append(('ERR',0,q[-7:])); continue
    x=score(R[q],va,lambda n:'sub_0000000%s@'%va in n); B.setdefault(va,[]).append((x[0],x[1],q.split('ms_')[1]))
for v,b in sorted(B.items()): 
    c=[z for z in b if z[0]!='ERR']; print(v,min(c) if c else b[0],F['0x0000000'+v]['size'])
