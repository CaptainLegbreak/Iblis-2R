import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import i8
def cast(s,how):
    s=s.replace('std::atomic<int> nRefs; ','long volatile nRefs;     ')
    P='(*(std::atomic<int>*)&nRefs)'
    if how&1: s=s.replace('nRefs-- == 1',P+'-- == 1')
    if how&2: s=s.replace('++nRefs;',P+'++;')
    else: s=s.replace('++nRefs;','++'+P[1:-1]+';')
    return s
def e3():
    for k,s in i8.e3():
        for h in(1,3): yield k+str(h),cast(s,h)
        yield k+'0',s.replace('++nRefs;','nRefs++;')
def d8():
    s=open('/root/s/tx/1410D8860.cpp').read()
    s=s.replace('extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);\nextern "C" long _InterlockedIncrement(long volatile* pAddend);\n#pragma intrinsic(_InterlockedExchangeAdd)\n#pragma intrinsic(_InterlockedIncrement)\n','#include <atomic>\n')
    a=s
    for std in(0,1):
      for inc in('++*(std::atomic<int>*)&tRef.p->nRefs;','(*(std::atomic<int>*)&tRef.p->nRefs)++;'):
        t=s.replace('_InterlockedIncrement(&tRef.p->nRefs);',inc).replace('_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1','(*(std::atomic<int>*)&pShared->nRefs)-- == 1')
        if std: t='// iblis: std:c++17\n'+t
        t2=t.replace('    Tag_1410D8860 tTag;\n','').replace('&tRef, tTag, pArg5','&tRef, pArg5').replace('const Tag_1410D8860& tTag, ','')
        yield '%d%d'%(std,inc[0]=='('),t
        yield '%d%dn'%(std,inc[0]=='('),t2
