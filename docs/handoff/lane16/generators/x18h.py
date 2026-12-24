import itertools
S=open('/root/s/tx/base_1407A6F20.cpp').read()
A='    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }\n'
C='''    __forceinline Text_1407A6F20(const Text_1407A6F20& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
'''
N='    __forceinline Named_1407A6F20(const Text_1407A6F20& t) : tView(t), tOwner(t) {}\n'
U='''    if (tFound.n == g_0000000141C48F60)
        tFound = tNames.Add(Named_1407A6F20(tText));
'''
G='''        unsigned int nGrow;
        if (!n)
            nGrow = n + 8;
        else
        {
            nGrow = n + 8 + (n >> 1);
            if (nGrow < n)
                return false;
        }
        return sub_000000014077ED80((TripleArray_14077ED80*)this, nGrow);
'''
for x in(A,C,N,U,G): assert x in S,x
def gen():
    As=[A,'    __forceinline void AddRef() { _InterlockedIncrement(&nRefs); }\n','    __forceinline void AddRef() { ((std::atomic<int>*)&nRefs)->fetch_add(1, std::memory_order_relaxed); }\n']
    Cs=[C,C.replace(' : pShared(t.pShared)\n    {\n        if (pShared)\n            pShared->AddRef();','\n    {\n        pShared = t.pShared;\n        if (pShared)\n            pShared->AddRef();'),
        C.replace(' : pShared(t.pShared)\n    {\n        if (pShared)\n            pShared->AddRef();','\n    {\n        if (t.pShared)\n            t.pShared->AddRef();\n        pShared = t.pShared;'),
        C.replace(' : pShared(t.pShared)\n    {\n        if (pShared)\n            pShared->AddRef();',' : pShared(nullptr)\n    {\n        Shared_00000001405A5060* p = t.pShared;\n        pShared = p;\n        if (p)\n            p->AddRef();')]
    Us=[U,U.replace('        tFound = tNames.Add(Named_1407A6F20(tText));\n','    {\n        Named_1407A6F20 tNew(tText);\n        tFound = tNames.Add((Named_1407A6F20&&)tNew);\n    }\n'),
       '''    if (tFound.n != g_0000000141C48F60)
        return tFound;
    return tNames.Add(Named_1407A6F20(tText));
''','''    if (tFound.n == g_0000000141C48F60)
        return tNames.Add(Named_1407A6F20(tText));
''']
    Gs=[G,G.replace('n + 8 + (n >> 1)','(n >> 1) + 8 + n'),G.replace('nGrow = n + 8 + (n >> 1)','nGrow = n + 8;\n            nGrow += n >> 1'),
      '''        unsigned int nGrow = n ? n + 8 + (n >> 1) : n + 8;
        if (nGrow < n)
            return false;
        return sub_000000014077ED80((TripleArray_14077ED80*)this, nGrow);
''','''        unsigned int nGrow = GrowTo_1407A6F20(n);
        if (nGrow < n)
            return false;
        return sub_000000014077ED80((TripleArray_14077ED80*)this, nGrow);
''']
    for (ai,a),(ci,c),(ui,u),(gi,g) in itertools.product(enumerate(As),enumerate(Cs),enumerate(Us),enumerate(Gs)):
        t=S.replace(A,a).replace(C,c).replace(U,u).replace(G,g)
        if gi==4: t=t.replace('struct Names_1407A6F20\n','__forceinline unsigned int GrowTo_1407A6F20(unsigned int n) { return n + 8 + (n > 0 ? n >> 1 : 0); }\nstruct Names_1407A6F20\n',1)
        if ai==1: t=t.replace('#include <atomic>\n','#include <atomic>\nextern "C" long _InterlockedIncrement(long volatile*);\n#pragma intrinsic(_InterlockedIncrement)\n',1)
        yield '%d%d%d%d'%(ai,ci,ui,gi),t
