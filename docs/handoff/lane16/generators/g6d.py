import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6c,g6b
def gen():
    s=dict(g6c.gen())['10bool']
    i=s.index('    Ref_141054590 tRef;\n'); j=s.index('    sub_00000001410546A0(pOut, pArg'); k=s.index('    Shared_00000001405A5060* pShared = tRef.p;')
    call=s[j:k]; make=s[i:j]
    h=s.rindex('// 0x0000000141054590')
    yield 'base',s
    F='__forceinline Ref_141054590 Make_141054590(const Source_141054590* pSource)\n{\n'+make+'    return tRef;\n}\n\n'
    t=s[:h]+F+s[h:]
    yield 'make',t.replace(make,'    Ref_141054590 tRef = Make_141054590(pSource);\n').replace('{\n    Ref_141054590 tRef = Make_141054590(pSource);\n    return tRef;\n}\n\n','{\n'+make+'    return tRef;\n}\n\n') if False else s[:h]+F+s[h:i]+'    Ref_141054590 tRef = Make_141054590(pSource);\n'+s[j:]
    yield 'out',s[:h]+F.replace('Ref_141054590 Make','void Make').replace('(const','(Ref_141054590& tRef, const').replace('    Ref_141054590 tRef;\n','').replace('    return tRef;\n','')+s[h:i]+'    Ref_141054590 tRef;\n    Make_141054590(tRef, pSource);\n'+s[j:]
    yield 'pre',s[:i]+'    bool bForce = false;\n'+s[i:].replace('&tRef, false','&tRef, bForce')
    D='''    __forceinline ~Ref_141054590()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
'''
    e=s[k:s.index('    return pOut;\n')]
    st='struct Ref_141054590\n{\n    Shared_00000001405A5060* p;\n'
    assert st in s
    u=s.replace(e,'')
    C='    __forceinline Ref_141054590() {}\n    __forceinline Ref_141054590(Shared_00000001405A5060* pOther) : p(pOther) { if (p) _InterlockedIncrement(&p->nRefs); }\n    __forceinline Ref_141054590(const Ref_141054590& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }\n'
    u=u.replace(st,st+C+D)
    yield 'dtor',u
    i=u.index('    Ref_141054590 tRef;\n'); j=u.index('    sub_00000001410546A0(pOut, pArg'); h=u.rindex('// 0x0000000141054590')
    M='''    if (pSource->pNode)
    {
        Ref_141054590 tRef(pSource->pNode->pRef);
        const Name_141054590* pName = (const Name_141054590*)pSource->pOther;
        if (HasText_141054590(pName))
        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            tRef.sub_0000000140773F70(pText, nLength);
        }
        return tRef;
    }
    return Ref_141054590((Shared_00000001405A5060*)pSource->pOther);
'''
    F='__forceinline Ref_141054590 Make_141054590(const Source_141054590* pSource)\n{\n'+M+'}\n\n'
    yield 'dmake',u[:h]+F+u[h:i]+'    Ref_141054590 tRef = Make_141054590(pSource);\n'+u[j:]
    c2=u[j:u.index('\n',j)+1]
    yield 'dtemp',(u[:h]+F+u[h:i]+c2.replace('&tRef','&(const Ref_141054590&)Make_141054590(pSource)')+u[j+len(c2):]).replace('Ref_141054590* pRef, bool','const Ref_141054590* pRef, bool')
    G='__forceinline Ref_141054590 Make_141054590(const Source_141054590* pSource)\n{\n'+u[i:j]+'    return tRef;\n}\n\n'
    yield 'gmake',u[:h]+G+u[h:i]+'    Ref_141054590 tRef = Make_141054590(pSource);\n'+u[j:]
    yield 'gtemp',(u[:h]+G+u[h:i]+c2.replace('&tRef','&(const Ref_141054590&)Make_141054590(pSource)')+u[j+len(c2):]).replace('Ref_141054590* pRef, bool','const Ref_141054590* pRef, bool')
