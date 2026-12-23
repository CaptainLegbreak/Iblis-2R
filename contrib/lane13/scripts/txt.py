# txt.py VA... : quest text family: combine forms of the check, the ids, the class id type, the flag getter
import sys,re,os,itertools
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,'/root/s/perm')
from lev import *
from chk import sub,CK,CF
CC=re.compile(r'inline (?:unsigned )?int UNITS_GetClassId\((\w+)\* (\w+)\)\s*\{[^{}]*\}')
CF=CF+['auto p=P->A;for(int i=0;i<P->C;++i,++p){if(*p==id)return 1;}return 0;','auto p=P->A;for(int i=0;i<P->C;++i){if(*p++==id)return 1;}return 0;','int n=P->C;auto p=P->A;for(int i=0;i<n;++i,++p){if(*p==id)return 1;}return 0;','long long n=P->C;auto p=P->A;for(long long i=0;i<n;++i,++p){if(*p==id)return 1;}return 0;','unsigned long long n=P->C;for(unsigned long long i=0;i<n;++i){if(P->A[i]==id)return 1;}return 0;']
def one(v):
  try:
    B=[(n,open(q).read()) for q,n in [(R+'/queue/attempted/%s/best.cpp'%v,'best')]+[(R+'/work/%s/%s.cpp'%(v,x),x) for x in('ex','bit','ck','lv')] if os.path.exists(q)]
    V={}
    for n,s in B:
        V.setdefault(s,n)
        for c in (-1,7):
            z=s if c<0 else sub(s,CK,CF,c,'int')
            if not z: continue
            for i in (0,2):
                y=ids(z,i)
                if not y: continue
                m=CC.search(y)
                H=[y]
                if m:
                    for t in('int','unsigned int'):
                        for b in('return !p ? -1 : p->dwClassId;','%s n = -1; if (p) n = p->dwClassId; return n;'%t): H.append(y[:m.start()]+'inline %s UNITS_GetClassId(%s* p) { %s }'%(t,m[1],b)+y[m.end():])
                for k,h in enumerate(H):
                    # caller forms
                    J=[h,re.sub(r'!pQuestArg->pPlayer \? -1 : pQuestArg->pPlayer->(\w+)',r'UNITS_GetUnitId(pQuestArg->pPlayer)',h)]
                    if J[1]!=h:
                        f=re.search(r'!pQuestArg->pPlayer \? -1 : pQuestArg->pPlayer->(\w+)',h)[1]
                        a=J[1]; m2=re.search(r'inline int QUESTS_CheckPlayerGUID',a)
                        J=[h]+[a[:m2.start()]+'inline %s UNITS_GetUnitId(D2UnitStrc* p) { %s nId = -1; if (p) nId = p->%s; return nId; }\n'%(t,t,f)+a[m2.start():] for t in('int','unsigned int')]
                    for j,x in enumerate(J): V.setdefault(x,'%s:c%di%dk%dj%d'%(n,c,i,k,j))
    K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q])
    os.makedirs(R+'/work/'+v,exist_ok=True); open(R+'/work/%s/tx.cpp'%v,'w').write(K[k])
    return v,r[0],r[k],V[K[k]],len(K)
  except Exception as e: return v,'ERR',repr(e)[:90]
if __name__=='__main__':
    with ProcessPoolExecutor(3) as ex:
        for r in ex.map(one,MY[1:]): print(*r,flush=True)
