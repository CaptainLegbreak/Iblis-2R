import sys,itertools; sys.path.insert(0,'/root/s/tx'); import x18c
B=dict(x18c.gen())['qba0b0000']
F0=x18c.F['b']
F={'b':F0,'p':F0.replace('        const unsigned int nItems','        const Named_140818040* const p = pData;\n        const unsigned int nItems').replace('&pData[i]','&p[i]'),
'q':F0.replace('        const unsigned int nItems = nSize;\n','        const unsigned int nNone = g_0000000141D38140;\n        const unsigned int nItems = nSize;\n').replace('return g_0000000141D38140','return nNone')}
F['pq']=F['q'].replace('        const unsigned int nItems','        const Named_140818040* const p = pData;\n        const unsigned int nItems').replace('&pData[i]','&p[i]')
M0='    __forceinline Text_140818040(Text_140818040&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n'
M={'0':M0,'s':'    __forceinline Text_140818040(Text_140818040&& t) : pShared(nullptr)\n    {\n        Shared_0000000140614050* p = pShared;\n        pShared = t.pShared;\n        t.pShared = p;\n    }\n'}
NW='        tFound = tNames.Add(Named_140818040(tText));\n'; assert NW in B
MV='    __forceinline Named_140818040(Named_140818040&& t) : tView(t.tView), tOwner((Text_140818040&&)t.tOwner) {}\n'; assert MV in B
U='''    {
        union Held
        {
            Named_140818040 t;
            __forceinline Held(const Text_140818040& tText) : t(tText) {}
            __forceinline ~Held() { t.~Named_140818040(); }
        } tNew(tText);
        tFound = tNames.Add((Named_140818040&&)tNew.t);
    }
'''
def gen():
    for f,m,u,at,mv in itertools.product(F,M,(0,1,2),(0,1,2),(0,1)):
        s=B.replace(F0,F[f]).replace(M0,M[m])
        if u==1: s=s.replace(NW,U)
        if u==2: s=s.replace(NW,'    {\n        Named_140818040 tNew(tText);\n        tFound = tNames.Add(static_cast<Named_140818040&&>(tNew));\n    }\n')
        if at==1: s=s.replace('++*(std::atomic<int>*)&nRefs;','_InterlockedIncrement(&nRefs);').replace('if ((*(std::atomic<int>*)&nRefs)-- == 1)','if (_InterlockedExchangeAdd(&nRefs, -1) == 1)').replace('#include <atomic>\n','#include <atomic>\nextern "C" long _InterlockedExchangeAdd(long volatile*, long);\nextern "C" long _InterlockedIncrement(long volatile*);\n#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)\n')
        if at==2: s=s.replace('    long volatile nRefs;                    // 0x08','    std::atomic<int> nRefs;                 // 0x08').replace('*(std::atomic<int>*)&nRefs','nRefs')
        if mv: s=s.replace(MV,'    __forceinline Named_140818040(Named_140818040&& t) : tOwner((Text_140818040&&)t.tOwner) { tView = t.tView; }\n')
        yield f+m+'%d%d%d'%(u,at,mv),s
