# h.py VA label: all ways of forming first/last/count on one variant of en_VA.py (label = best one), scored
import sys,re,subprocess
v=sys.argv[1]; l=' '.join(sys.argv[2:]); g={}; exec(open(f'/home/claude/s/en_{v}.py').read(),g); b=g['TEXTS'][g['LAB'].index(l)]
m=re.search(r'        const T\* pFirst = tOther.pData;\n        const T\* pLast = tOther.pData \+ tOther.nSize;\n(.*?)        if \(nCount\)\n',b,re.S) or re.search(r'        const T\* pLast = .*?\n.*?\n(.*?)        if \(nCount\)\n',b,re.S)
P=['tOther.pData','tOther.begin()','pOther->pData','(&tOther)->pData','pD']; Z=['tOther.nSize','pOther->nSize','nN','(long long)tOther.nSize']
ST={'':'','pO':'        const InPlaceArray* const& pOther = &tOther;\n','pO2':'        const InPlaceArray* pOther = &tOther;\n','nN':'        const unsigned long long nN = tOther.nSize;\n','nNr':'        const unsigned long long& nN = tOther.nSize;\n','pD':'        const T* pD = tOther.pData;\n','pDr':'        T* const& pD = tOther.pData;\n','pDn':'        const unsigned long long nN = tOther.nSize;\n        const T* pD = tOther.pData;\n','pDn2':'        const T* pD = tOther.pData;\n        const unsigned long long nN = tOther.nSize;\n','rn':'        const T* const& pD = tOther.pData;\n        const unsigned long long& nN = tOther.nSize;\n'}
CN=['        const unsigned long long nCount = pLast - pFirst;\n','        const long long nBytes = (const char*)pLast - (const char*)pFirst;\n        const unsigned long long nCount = nBytes / (long long)sizeof(T);\n']
L=[];X=[]
for s,st in ST.items():
    for p in P:
        if ('pOther' in p)!=('pO' in s) and 'pOther' in p+st: continue
        if (p=='pD')!=('pD' in st) and (p=='pD' or 'pD ' in st): continue
        for z in Z:
            if ('pOther' in z)!=('pOther' in st): continue
            if (z=='nN')!=('nN' in st) : continue
            for o in(0,1,2):
                for a in ('%s + %s'%(p,z),'&%s[%s]'%(p,z),'%s + %s'%(z,p)):
                    F='        const T* pFirst = %s;\n'%p; K='        const T* pLast = %s;\n'%a
                    if o==2: F='        const T* pFirst = %s;\n'%p; K='        const T* pLast = pFirst + %s;\n'%z
                    t=(K+F) if o==1 else F+K
                    if o==2 and a!='%s + %s'%(p,z): continue
                    L.append('%s|%s|%s|%d'%(s,a,z,o)); X.append(b.replace(m[0],st+t+CN[0]+'        if (nCount)\n'))
u={}; 
for a,x in zip(L,X): u.setdefault(x,a)
L=list(u.values());X=list(u)
open(f'/home/claude/s/en_{v}.py','w').write('LAB=%r\nTEXTS=%r\n'%(L,X)); print(len(L))
print(subprocess.run(['qz',v,f'/home/claude/s/en_{v}.py','400'],capture_output=True,text=True).stdout[:700])
