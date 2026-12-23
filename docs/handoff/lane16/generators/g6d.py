import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6c,g6b
def gen():
    s=dict(g6c.gen())['10bool']
    i=s.index('    Ref_1410D8860 tRef;\n'); j=s.index('    sub_00000001410D8970(pOut, pArg'); k=s.index('    Shared_0000000140614050* pShared = tRef.p;')
    call=s[j:k]; make=s[i:j]
    h=s.rindex('// 0x00000001410D8860')
    yield 'base',s
    F='__forceinline Ref_1410D8860 Make_1410D8860(const Source_1410D8860* pSource)\n{\n'+make+'    return tRef;\n}\n\n'
    t=s[:h]+F+s[h:]
    yield 'make',t.replace(make,'    Ref_1410D8860 tRef = Make_1410D8860(pSource);\n').replace('{\n    Ref_1410D8860 tRef = Make_1410D8860(pSource);\n    return tRef;\n}\n\n','{\n'+make+'    return tRef;\n}\n\n') if False else s[:h]+F+s[h:i]+'    Ref_1410D8860 tRef = Make_1410D8860(pSource);\n'+s[j:]
    yield 'out',s[:h]+F.replace('Ref_1410D8860 Make','void Make').replace('(const','(Ref_1410D8860& tRef, const').replace('    Ref_1410D8860 tRef;\n','').replace('    return tRef;\n','')+s[h:i]+'    Ref_1410D8860 tRef;\n    Make_1410D8860(tRef, pSource);\n'+s[j:]
    yield 'pre',s[:i]+'    bool bForce = false;\n'+s[i:].replace('&tRef, false','&tRef, bForce')
    D='''    __forceinline ~Ref_1410D8860()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
'''
    e=s[k:s.index('    return pOut;\n')]
    st='struct Ref_1410D8860\n{\n    Shared_0000000140614050* p;\n'
    assert st in s
    u=s.replace(e,'')
    C='    __forceinline Ref_1410D8860() {}\n    __forceinline Ref_1410D8860(Shared_0000000140614050* pOther) : p(pOther) { if (p) _InterlockedIncrement(&p->nRefs); }\n    __forceinline Ref_1410D8860(const Ref_1410D8860& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }\n'
    u=u.replace(st,st+C+D)
    yield 'dtor',u
    i=u.index('    Ref_1410D8860 tRef;\n'); j=u.index('    sub_00000001410D8970(pOut, pArg'); h=u.rindex('// 0x00000001410D8860')
    M='''    if (pSource->pNode)
    {
        Ref_1410D8860 tRef(pSource->pNode->pRef);
        const Name_1410D8860* pName = (const Name_1410D8860*)pSource->pOther;
        if (HasText_1410D8860(pName))
        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            tRef.sub_00000001407E5090(pText, nLength);
        }
        return tRef;
    }
    return Ref_1410D8860((Shared_0000000140614050*)pSource->pOther);
'''
    F='__forceinline Ref_1410D8860 Make_1410D8860(const Source_1410D8860* pSource)\n{\n'+M+'}\n\n'
    yield 'dmake',u[:h]+F+u[h:i]+'    Ref_1410D8860 tRef = Make_1410D8860(pSource);\n'+u[j:]
    c2=u[j:u.index('\n',j)+1]
    yield 'dtemp',(u[:h]+F+u[h:i]+c2.replace('&tRef','&(const Ref_1410D8860&)Make_1410D8860(pSource)')+u[j+len(c2):]).replace('Ref_1410D8860* pRef, bool','const Ref_1410D8860* pRef, bool')
    G='__forceinline Ref_1410D8860 Make_1410D8860(const Source_1410D8860* pSource)\n{\n'+u[i:j]+'    return tRef;\n}\n\n'
    yield 'gmake',u[:h]+G+u[h:i]+'    Ref_1410D8860 tRef = Make_1410D8860(pSource);\n'+u[j:]
    yield 'gtemp',(u[:h]+G+u[h:i]+c2.replace('&tRef','&(const Ref_1410D8860&)Make_1410D8860(pSource)')+u[j+len(c2):]).replace('Ref_1410D8860* pRef, bool','const Ref_1410D8860* pRef, bool')
