import itertools,sys; sys.path.insert(0,'/root/s/tx'); import x18i
S=dict(x18i.gen())['0120']
MV='    __forceinline Text_140818040(Text_140818040&& t) : pShared(t.pShared) { t.pShared = nullptr; }\n'
CP='''    __forceinline Text_140818040(const Text_140818040& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
'''
N1='    __forceinline Named_140818040(const Text_140818040& t) : tView(t), tOwner(t) {}\n'
N2='    __forceinline Named_140818040(Named_140818040&& t) : tView(t.tView), tOwner((Text_140818040&&)t.tOwner) {}\n'
DT='''        if (pShared != 0)
            pShared->Release();
'''
DT=DT if DT in S else DT.replace(' != 0','')
for x in(MV,CP,N1,N2,DT): assert x in S,x
def gen():
    M=[MV,'    __forceinline Text_140818040(Text_140818040&& t) : pShared(nullptr) { Swap(t); }\n    __forceinline void Swap(Text_140818040& t) { Shared_0000000140614050* p = pShared; pShared = t.pShared; t.pShared = p; }\n',
       '    __forceinline Text_140818040(Text_140818040&& t) { *(void**)this = *(void**)&t; *(void**)&t = nullptr; }\n',
       '    __forceinline Text_140818040(Text_140818040&& t) { *(unsigned long long*)&pShared = *(unsigned long long*)&t.pShared; t.pShared = nullptr; }\n',
       '    static __forceinline Shared_0000000140614050* Take(Shared_0000000140614050** pp) { Shared_0000000140614050* p = *pp; *pp = nullptr; return p; }\n    __forceinline Text_140818040(Text_140818040&& t) : pShared(Take(&t.pShared)) {}\n']
    C=[CP,'''    static __forceinline void Add(Shared_0000000140614050* const* pp) { if (*pp) (*pp)->AddRef(); }
    __forceinline Text_140818040(const Text_140818040& t) : pShared(t.pShared) { Add(&pShared); }
''',CP.replace(' : pShared(t.pShared)\n    {','\n    {\n        *(void**)this = *(void* const*)&t;'),
     CP.replace(' : pShared(t.pShared)\n    {\n        if (pShared)','\n    {\n        pShared = t.pShared;\n        if (t.pShared)')]
    N=[(N1,N2),(N1.replace(' : tView(t), tOwner(t) {}',' : tOwner(t) { tView = View_140818040(t); }'),N2),
       (N1.replace(' : tView(t), tOwner(t) {}',' : tView(t), tOwner(t) {}'),N2.replace(' : tView(t.tView), tOwner(',' : tOwner(').replace(' {}',' { tView = t.tView; }')),
       (N1,''),
       (N1.replace('{}','{ tView = View_140818040(tOwner); }').replace('tView(t), ',''),N2)]
    D=[DT,'        Shared_0000000140614050* p = pShared;\n        pShared = nullptr;\n        if (p)\n            p->Release();\n','        Drop(&pShared);\n']
    for (mi,m),(ci,c),(ni,n),(di,d) in itertools.product(enumerate(M),enumerate(C),enumerate(N),enumerate(D)):
        t=S.replace(MV,m+'    static __forceinline void Drop(Shared_0000000140614050** pp) { if (*pp) (*pp)->Release(); }\n').replace(CP,c).replace(N1,n[0]).replace(N2,n[1]).replace(DT,d)
        yield '%d%d%d%d'%(mi,ci,ni,di),t
