# chk.py LIST OUT : canonical player list helpers (check and add), unsigned / -1-first ids, then flag helper forms on the best
import sys,re,os
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,"/root/s/perm")
from lev import *
FN=lambda n,ret:re.compile(r'(?:__forceinline|inline)\s+%s\s+(\w*%s\w*)\s*\(\s*(\w+)\s*\*\s*(\w+)\s*,\s*(?:const\s+)?(?:int|unsigned int|unsigned|uint32_t)\s+(\w+)\s*\)\s*(\{(?:[^{}]|\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\})*\})'%(ret,n),re.S)
CK=FN('CheckPlayer','(?:int|bool)'); AD=FN('(?:AddPlayer|AddGUID|AddGuid)','void')
def flds(p,b):
    f=set(re.findall(r'%s->(\w+)'%p,b)); a=re.search(r'%s->(\w+)\s*(?:\[|\+)'%p,b) or re.search(r'\*\s*\w+ = %s->(\w+);'%p,b)
    if not a: return None
    r=f-{a[1]}
    return (a[1],r.pop()) if len(r)==1 else None
CF=['for(int i=0;i<P->C;++i){if(P->A[i]==id)return 1;}return 0;','for(unsigned int i=0;i<P->C;++i){if(P->A[i]==id)return 1;}return 0;','int i=0;while(i<P->C){if(P->A[i]==id)return 1;++i;}return 0;','const int n=P->C;for(int i=0;i<n;++i){if(P->A[i]==id)return 1;}return 0;']
AF=['if(P->C>=32)return;for(int i=0;i<P->C;++i){if(P->A[i]==id)return;}P->A[P->C]=id;++P->C;','if(P->C<32){for(int i=0;i<P->C;++i){if(P->A[i]==id)return;}P->A[P->C]=id;++P->C;}']
def sub(s,R_,F,k,ty):
    m=R_.search(s)
    if not m: return None
    fl=flds(m[3],m[5])
    if not fl: return None
    b=F[k].replace('P->A','%s->%s'%(m[3],fl[0])).replace('P->C','%s->%s'%(m[3],fl[1])).replace('id)','%s)'%m[4]).replace('=id;','=%s;'%m[4])
    h=re.match(r'(.*?)\(',m[0],re.S)[1]
    return s[:m.start()]+'%s(%s* %s, %s %s) { %s }'%(h,m[2],m[3],ty,m[4],b)+s[m.end():]
def one(v):
    try:
        B={}
        for q,n in [(R+'/queue/attempted/%s/best.cpp'%v,'best')]+[(R+'/work/%s/%s.cpp'%(v,x),x) for x in('ex','tg','gd','bit','lv')]:
            if os.path.exists(q): B[n]=open(q,errors='replace').read()
        V={}; 
        for n,s in B.items():
            V.setdefault(s,n+':-')
            for ty in('int','unsigned int'):
                for a in range(-1,2):
                    for c in range(-1,4):
                        z=s
                        if a>=0: z=sub(z,AD,AF,a,ty)
                        if c>=0 and z: z=sub(z,CK,CF,c,ty)
                        if not z: continue
                        for i in range(3):
                            y=ids(z,i)
                            if y:
                                if i: y=re.sub(r'\b(?:unsigned )?int (\w+) = -1;(\s*if \([^\n]*\)\s*\1 = [^;\n]*->\w+;)',(r'unsigned int' if i==2 else 'int')+r' \1 = -1;\2',y)
                                V.setdefault(y,n+':a%dc%d%si%d'%(a,c,ty[0],i))
        if len(V)<=len(B): return v,None
        K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q]); b=min(r[i] for i,x in enumerate(K) if V[x].endswith(':-'))
        L=V_(K[k]); K2=list(L); r2=ev(v,K2); k2=min(range(len(r2)),key=lambda q:r2[q])
        f,sc=(K[k],r[k]) if r[k]<=r2[k2] else (K2[k2],r2[k2])
        if sc<b: os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/ck.cpp'%v,'w').write(f)
        return v,b,sc,V[K[k]],L[K2[k2]],len(V)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(MY[1]).read().split(); O=open(MY[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
