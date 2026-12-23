# fam.py VA:file ... : text family: all proven helper forms, then flag getter forms, constant order and class id type
import sys,re,os
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,'/root/s/perm')
from lev import *
from masks import mk
CKB='''inline int QUESTS_CheckPlayerGUID(%s* %s, %s %s)
{
    const long long nCount = %s->%s;
    if (nCount)
    {
        long long i = 0;
        const int* pGUID = %s->%s;
        do
        {
            if (*pGUID == %s)
                return 1;
            ++i;
            ++pGUID;
        } while (i < nCount);
    }
    return 0;
}
'''
def norm(s,t):
    m=re.search(r'inline int QUESTS_CheckPlayerGUID\((\w+)\* (\w+), (?:unsigned )?int (\w+)\)\s*(\{(?:[^{}]|\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\})*\})\n?',s)
    A=re.search(r'(\w+)\[(?:32|0x20)\]',s)[1]; C=re.search(r'%s->(\w*[cC]ount)'%m[2],m[4])[1]
    s=s[:m.start()]+CKB%(m[1],m[2],'int',m[3],m[2],C,m[2],A,m[3])+s[m.end():]
    f=re.search(r'inline (?:unsigned )?int UNITS_GetUnitId\([^)]*\)\s*\{[^{}]*\}\n?',s)
    s=re.sub(r'inline (?:unsigned )?int UNITS_GetClassId\((\w+)\* (\w+)\)\s*\{[^{}]*?(\w*[cC]lass\w*)[^{}]*\}',r'inline %s UNITS_GetClassId(\1* \2) { %s nId = -1; if (\2) nId = \2->\3; return nId; }'%(t,t),s)
    # local id block -> helper
    b=re.search(r'\n *(?:unsigned )?int (\w+) = -1;\s*if \((\w+->\w+)\)\s*\1 = \2->(\w+);',s)
    e=re.search(r'!(pQuestArg->pPlayer) \? -1 : \1->(\w+)',s)
    fld=b[3] if b else e[2] if e else re.search(r'->(\w+)',f[0])[1]
    if f: s=s[:f.start()]+s[f.end():]
    if b: s=s.replace(b[0],'').replace('GUIDs, %s)'%b[1],'GUIDs, UNITS_GetUnitId(%s))'%b[2])
    if e: s=s.replace(e[0],'UNITS_GetUnitId(pQuestArg->pPlayer)')
    i=s.index('inline int QUESTS_CheckPlayerGUID')
    s=s[:i]+'inline %s UNITS_GetUnitId(D2UnitStrc* pUnit) { %s nId = -1; if (pUnit) nId = pUnit->%s; return nId; }\n'%(t,t,fld)+s[i:]
    return s
def one(a):
    v,f=a.split(':')
    try:
        s0=open(R+('/work/%s/%s.cpp'%(v,f) if f!='best' else '/queue/attempted/%s/best.cpp'%v)).read(); V={s0:'0'}
        for t in('unsigned int','int'):
            z0=norm(s0,t)
            for n,z in((t,z0),(t+'M',mk(z0))):
                for y,x in V_(z).items():
                    if 'i0' in x and 'k0' in x: 
                        V.setdefault(y,n+x); V.setdefault(re.sub(r'(\n    const int nQuest = pQuestData->nQuest;)(\n    D2_ASSERT\(pQuestFlags\);)',r'\2\1',y),n+x+'q')
                        V.setdefault(re.sub(r'\n    const int nQuest = pQuestData->nQuest;','',y).replace('Flags, nQuest,','Flags, pQuestData->nQuest,'),n+x+'n')
        K=list(V); r=ev(v,K); q=sorted(range(len(r)),key=lambda k:r[k]); open(R+'/work/%s/fm.cpp'%v,'w').write(K[q[0]])
        return v,[(r[k],V[K[k]]) for k in q[:4]],r[0],len(K)
    except Exception as e: return v,'ERR',repr(e)[:100]
if __name__=='__main__':
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,MY[1:]): print(*r,flush=True)
