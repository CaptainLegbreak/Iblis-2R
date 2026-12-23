# idiom.py LO HI [MIN]: open functions nobody has a source for, whose callees are nearly all ones that matched sources call; ranked by how familiar the callees are
import json,os,sys,re,glob,collections,pickle
R='/home/claude/iblis-2r/'; lo,hi=int(sys.argv[1]),int(sys.argv[2])
c=json.load(open(R+'build/callgraph.json'))['callees']; f={x[0].upper().replace('0X','').lstrip('0'):x for x in json.load(open(R+'build/functions.json'))['functions']}
n=lambda x:str(x if not isinstance(x,(list,tuple)) else x[0]).upper().replace('0X','').lstrip('0')
m=set(os.listdir(R+'queue/matched'))|set(os.listdir(R+'queue/submitted')); cl={x[:-5] for x in os.listdir(R+'queue/claimed')}
use=collections.Counter()
for a,l in c.items():
    if n(a) in m:
        for b in {n(b) for b in l}: use[b]+=1
r=[]
for a,l in c.items():
    v=n(a); x=f.get(v)
    if not x or x[2] in('middleware','protected','stub','missing') or v in m or v in cl or not lo<=x[1]<=hi or int(v,16)<0x140022A50: continue
    if os.path.exists(R+'queue/attempted/%s/best.cpp'%v): continue
    cs={n(b) for b in l}
    if not cs or any(f.get(b,[0,0,''])[2]=='protected' for b in cs): continue
    k=min(use[b] for b in cs); u=sum(use[b]<2 for b in cs)
    r.append((u,-k,x[1],v,len(cs)))
r.sort()
if __name__=='__main__': print(len(r)); print(' '.join('%s(%d,%d,min%d)'%(v,s,nn,-k) for u,k,s,v,nn in r if u==0)[:6000])
