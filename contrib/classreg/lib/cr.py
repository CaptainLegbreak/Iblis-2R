from nx import *
OPD='''
inline void* operator new(unsigned long long nSize, int) noexcept { return AllocateObject(nSize, 8); }
'''
def crv(s,first=(0,1),fi=('__forceinline','inline')):
    """all ways to write the helper that allocates and constructs, for a source out of nx(s,0,c)"""
    m=re.search(r'inline void\* AllocateObject\(.*?\n\}\n',s,re.S); s=s.replace(m.group(0),m.group(0)+OPD)
    s=s.replace(REF,'@@CR@@',1); u='MemberInfo* pMember = Create<T>(pClass, szName, pValue);\n'
    bodies={'new':'    return new (8) T(pClass, szName, pValue);\n','ter':'    void* pMemory = AllocateObject(sizeof(T), 8);\n    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;\n','ret':'    void* pMemory = AllocateObject(sizeof(T), 8);\n    if (!pMemory)\n        return 0;\n    return new (pMemory) T(pClass, szName, pValue);\n','ret2':'    void* pMemory = AllocateObject(sizeof(T), 8);\n    if (pMemory)\n        return new (pMemory) T(pClass, szName, pValue);\n    return 0;\n'}
    P=[('struct ClassInfo* pClass','struct ClassInfo* const& pClass'),('const char* szName','const char* const& szName'),('void* pValue','void* const& pValue')]
    for f in first:
        t=s if not f else s.replace(AO[1],'    '+u)
        for fl in fi:
            for bn,bd in bodies.items():
                for k in range(8):
                    ps=', '.join(P[i][k>>i&1] for i in range(3))
                    for rt in ('T',):
                        yield 'f%d %s %s r%d'%(f,fl[:3],bn,k),t.replace('@@CR@@','template <class T>\n%s %s* Create(%s)\n{\n%s}\n\n'%(fl,rt,ps,bd))
    yield 'cur',s.replace('@@CR@@','').replace('        '+u,AO[0])
