import sys,itertools; sys.path.insert(0,'/root/s/tx'); import x18c
B=dict(x18c.gen())['qba0b0000']
F0=x18c.F['b']
F={'b':F0,'p':F0.replace('        const unsigned int nItems','        const Named_1407A6F20* const p = pData;\n        const unsigned int nItems').replace('&pData[i]','&p[i]'),
'q':F0.replace('        const unsigned int nItems = nSize;\n','        const unsigned int nNone = g_0000000141C48F60;\n        const unsigned int nItems = nSize;\n').replace('return g_0000000141C48F60','return nNone')}
F['pq']=F['q'].replace('        const unsigned int nItems','        const Named_1407A6F20* const p = pData;\n        const unsigned int nItems').replace('&pData[i]','&p[i]')
M0='    __forceinline Text_1407A6F20(Text_1407A6F20&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n'
M={'0':M0,'s':'    __forceinline Text_1407A6F20(Text_1407A6F20&& t) : pShared(nullptr)\n    {\n        Shared_00000001405A5060* p = pShared;\n        pShared = t.pShared;\n        t.pShared = p;\n    }\n'}
NW='        tFound = tNames.Add(Named_1407A6F20(tText));\n'; assert NW in B
MV='    __forceinline Named_1407A6F20(Named_1407A6F20&& t) : tView(t.tView), tOwner((Text_1407A6F20&&)t.tOwner) {}\n'; assert MV in B
U='''    {
        union Held
        {
            Named_1407A6F20 t;
            __forceinline Held(const Text_1407A6F20& tText) : t(tText) {}
            __forceinline ~Held() { t.~Named_1407A6F20(); }
        } tNew(tText);
        tFound = tNames.Add((Named_1407A6F20&&)tNew.t);
    }
'''
def gen():
    for f,m,u,at,mv in itertools.product(F,M,(0,1,2),(0,1,2),(0,1)):
        s=B.replace(F0,F[f]).replace(M0,M[m])
        if u==1: s=s.replace(NW,U)
        if u==2: s=s.replace(NW,'    {\n        Named_1407A6F20 tNew(tText);\n        tFound = tNames.Add(static_cast<Named_1407A6F20&&>(tNew));\n    }\n')
        if at==1: s=s.replace('++*(std::atomic<int>*)&nRefs;','_InterlockedIncrement(&nRefs);').replace('if ((*(std::atomic<int>*)&nRefs)-- == 1)','if (_InterlockedExchangeAdd(&nRefs, -1) == 1)').replace('#include <atomic>\n','#include <atomic>\nextern "C" long _InterlockedExchangeAdd(long volatile*, long);\nextern "C" long _InterlockedIncrement(long volatile*);\n#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)\n')
        if at==2: s=s.replace('    long volatile nRefs;                    // 0x08','    std::atomic<int> nRefs;                 // 0x08').replace('*(std::atomic<int>*)&nRefs','nRefs')
        if mv: s=s.replace(MV,'    __forceinline Named_1407A6F20(Named_1407A6F20&& t) : tOwner((Text_1407A6F20&&)t.tOwner) { tView = t.tView; }\n')
        yield f+m+'%d%d%d'%(u,at,mv),s
