# vone.py VA FILE : each helper in turn static / inline instead of forceinline
import sys,re; sys.path.insert(0,'/root')
from bt import *
va,p=sys.argv[1:3]; s=open(p).read(); V=[]
n=len(re.findall(r'^static __forceinline ',s,re.M))
def put(t,k):
    q='/root/x/ft/probe/vo_%s_%s.cpp'%(va,k); open(q,'w').write(t); V.append(q)
for r,t in (('st','static '),('in','inline ')):
    put(s.replace('static __forceinline ',t),r+'all')
    for i in range(n):
        c=[-1]
        def f(m): c[0]+=1; return t if c[0]==i else m.group(0)
        put(re.sub(r'^static __forceinline ',f,s,flags=re.M),r+str(i))
R=compile_units(V)
for q in V: print(q.split('_')[-1],score(R[q],va,lambda n:'sub_0000000%s@'%va in n) if R[q] else 'ERR',end='; ')
print()
