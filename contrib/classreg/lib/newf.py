import sys,re,itertools,random,collections; tgs=sys.argv[1].split(','); sys.argv=['x','']
_t=tgs; import hold; from hold import *; tgs=_t
OP=''';
inline void* operator new(unsigned long long nSize, int) noexcept { return AllocateObject(nSize, 8); }
'''
MI='    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;\n'
MM='void* pMemory = AllocateObject(sizeof(T), 8);\n'
FM=[('cur',None),('opn','MemberInfo* pMember = AA;\n'.replace('AA','new (8) T(pClass, szName, pValue)')),
('opnT','T* pMember = new (8) T(pClass, szName, pValue);\n'),
('ifelse','MemberInfo* pMember; if (pMemory) pMember = new (pMemory) T(pClass, szName, pValue); else pMember = 0;\n'),
('ifnelse','MemberInfo* pMember; if (!pMemory) pMember = 0; else pMember = new (pMemory) T(pClass, szName, pValue);\n'),
('pre0','MemberInfo* pMember = 0; if (pMemory) pMember = new (pMemory) T(pClass, szName, pValue);\n'),
('pre0T','T* pMember = 0; if (pMemory) pMember = new (pMemory) T(pClass, szName, pValue);\n'),
('mem','T* pT = (T*)pMemory; if (pT) new (pT) T(pClass, szName, pValue); MemberInfo* pMember = pT;\n'),
('dbl','T* pT = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0; MemberInfo* pMember = pT ? pT : 0;\n'),
('fun','MemberInfo* pMember = Create<T>(pClass, szName, pValue);\n'),('funop','MemberInfo* pMember = Create2<T>(pClass, szName, pValue);\n'),
]
HP='''template <class T> inline T* Create(ClassInfo* pClass, const char* szName, void* pValue) { void* pMemory = AllocateObject(sizeof(T), 8); if (!pMemory) return 0; return new (pMemory) T(pClass, szName, pValue); }
template <class T> inline T* Create2(ClassInfo* pClass, const char* szName, void* pValue) { return new (8) T(pClass, szName, pValue); }
'''
NC='''    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
'''
def vs(v,ks=('plain','agg')):
    out=[]
    for (k,nc,bv,e),s in variants(v):
        if k not in ks or nc or bv or e: continue
        for co in (0,1):
            for (n1,f1),(n2,f2) in itertools.product(FM,FM):
                q=s.replace('struct MemberInfo;\n',OP+'struct MemberInfo;\n',1)
                q=q.replace('struct MemberInfo\n{','@@HP',1); i=q.index('@@HP'); 
                q=q.replace('@@HP','template <class T> inline T* Create(ClassInfo* pClass, const char* szName, void* pValue);\ntemplate <class T> inline T* Create2(ClassInfo* pClass, const char* szName, void* pValue);\nstruct MemberInfo\n{')
                q=q.replace("// Adds a class's first member.",HP+"// Adds a class's first member.",1)
                if co: q=q.replace(NC,'    return new (8) ClassInfo();\n')
                a=q.index("// Adds a class's first member."); A,Z=q[:a],q[a:]
                def f(t,fm,ind):
                    if fm is None: return t
                    x=ind+MM+ind+MI.strip()+'\n'
                    if x not in t: return t
                    drop='(8)' in fm or 'Create' in fm
                    return t.replace(x,(ind+MM if not drop else '')+ind+fm)
                Z=f(Z,f1,'    '); A2=f(A,f2,'        ')
                if n2!='cur' and A2==A: continue
                out.append(((k,co,n1,n2),A2+Z))
    return out
if __name__=='__main__':
    for v in tgs:
        V=vs(v); d={}; 
        for n,s in V: d.setdefault(s,n)
        V=[(n,s) for s,n in d.items()]; R=mass.score(int(v,16),[x[1] for x in V],per=40); print(v,len(V))
        seen=collections.defaultdict(list)
        for r,x in zip(R,V): seen[r].append(x[0])
        for r in sorted(seen)[:7]: print('  ',r,len(seen[r]),seen[r][:6])
