# guidsw.py LIST OUT : player id lists: unsigned ids, helper forms; bases best/bit/ex/tg
import sys,re,os
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
AP=re.compile(r'(?:__forceinline|inline)\s+void\s+(\w+)\s*\(\s*(\w+)\s*\*\s*(\w+)\s*,\s*(?:const\s+)?(int|unsigned int|unsigned|uint32_t)\s+(\w+)\s*\)\s*(\{(?:[^{}]|\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\})*\})',re.S)
def gets(s):
    # inline getter of the id: make it unsigned
    s=re.sub(r'inline int (\w*(?:GetUnitId|GetId|UnitId|GetGUID|UnitGUID)\w*)\(',r'inline unsigned int \1(',s)
    s=re.sub(r'\bint (\w+) = -1;(\s*if \([^\n]*\)\s*\1 = [^;\n]*->(?:id|dwUnitId|nUnitId|nGUID|dwGUID|nId|unitId))',r'unsigned int \1 = -1;\2',s)
    s=re.sub(r'\b(?:const )?int (\w+) = ([^;\n]*\? [^;\n]*->\w+ : -1;)',r'const unsigned int \1 = \2',s)
    return s
def V_(s):
    o=[('-',s)]; m=AP.search(s); ms=[x for x in AP.finditer(s) if '32' in x[6] or '0x20' in x[6]]
    u=gets(s)
    if u!=s: o.append(('u',u))
    for t,b in(('',s),('u',u)):
        for m in [x for x in AP.finditer(b) if '32' in x[6] or '0x20' in x[6]][:1]:
            nm,T,p,ty,id_,body=m.groups()
            c=re.search(r'%s->(\w+)\s*>=\s*(?:32|0x20)'%p,body) or re.search(r'%s->(\w+)\s*<\s*(?:32|0x20)'%p,body); a=re.search(r'%s->(\w+)\[[^\]]*\]\s*=\s*%s'%(p,id_),body)
            if not c or not a: 
                a=re.search(r'%s->(\w+)\['%p,body)
                if not c or not a: continue
            c,a=c[1],a[1]
            F=['if({p}->{c}>=32)return;for(int i=0;i<{p}->{c};++i){{if({p}->{a}[i]=={d})return;}}{p}->{a}[{p}->{c}]={d};++{p}->{c};',
               'if({p}->{c}>=32)return;for(int i=0;i<{p}->{c};i++){{if({p}->{a}[i]=={d})return;}}{p}->{a}[{p}->{c}++]={d};',
               'if({p}->{c}<32){{for(int i=0;i<{p}->{c};++i){{if({p}->{a}[i]=={d})return;}}{p}->{a}[{p}->{c}]={d};++{p}->{c};}}',
               'if({p}->{c}>=32)return;for(int i=0;i<{p}->{c};++i){{if({p}->{a}[i]==(int){d})return;}}{p}->{a}[{p}->{c}]={d};++{p}->{c};']
            for k,f in enumerate(F):
                for y in('int','unsigned int'):
                    if k==3 and y=='int': continue
                    z=b[:m.start()]+'inline void %s(%s* %s, %s %s) { %s }'%(nm,T,p,y,id_,f.format(p=p,c=c,a=a,d=id_))+b[m.end():]
                    o.append((t+str(k)+y[0],z))
    return o
def one(v):
    try:
        B=[]
        for q,n in((R+'/queue/attempted/%s/best.cpp'%v,'best'),(R+'/work/%s/bit.cpp'%v,'bit'),(R+'/work/%s/ex.cpp'%v,'ex'),(R+'/work/%s/tg.cpp'%v,'tg')):
            if os.path.exists(q): B.append((n,open(q,errors='replace').read()))
        if not B: return v,None
        V=[(n+':'+x,y) for n,s in B for x,y in V_(s)]
        if len(V)==len(B): return v,None
        r=ev(v,[x[1] for x in V]); k=min(range(len(r)),key=lambda q:r[q]); b=min(r[i] for i,x in enumerate(V) if x[0].endswith(':-'))
        if r[k]<b: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/gd.cpp'%v,'w').write(V[k][1])
        return v,b,r[k],V[k][0],len(V)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(ARGS[1]).read().split(); O=open(ARGS[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
