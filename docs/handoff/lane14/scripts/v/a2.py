import sys; sys.path.insert(0,'/home/claude/v'); from al import *
B='''
struct Holder_140AB1920
{
    void* pUnk00;                           // 0x00
    void* pData;                            // 0x08

    ~Holder_140AB1920();
};

// Frees the held data.
// 0x0000000140AB1920
Holder_140AB1920::~Holder_140AB1920()
{
    if (pData)
        GetAllocator()->Free(pData);
}
'''
TEXTS=[HEAD+B];LAB=['a']
def A(l,x): TEXTS.append(HEAD+x);LAB.append(l)
A('ref',B.replace('        GetAllocator()->Free(pData);','        [this] { GetAllocator()->Free(pData); }();'))
A('loc',B.replace('    if (pData)\n        GetAllocator()->Free(pData);','    void* p = pData;\n    if (p)\n        GetAllocator()->Free(p);'))
TEXTS=[];LAB=[]
M='''
struct Buffer_140AB1920
{
    void* pData;                            // 0x00

    %s
};
struct Holder_140AB1920
{
    void* pUnk00;                           // 0x00
    Buffer_140AB1920 tData;                 // 0x08

    ~Holder_140AB1920();
};

// Frees the held data.
// 0x0000000140AB1920
Holder_140AB1920::~Holder_140AB1920()
{
}
'''
A('memb',M%'~Buffer_140AB1920() { if (pData) GetAllocator()->Free(pData); }')
A('membf',M%'__forceinline ~Buffer_140AB1920() { if (pData) GetAllocator()->Free(pData); }')
A('membrel',M%'~Buffer_140AB1920() { Release(); }\n    __forceinline void Release() { if (pData) GetAllocator()->Free(pData); }')
A('membnoex',M%'~Buffer_140AB1920() noexcept(false) { if (pData) GetAllocator()->Free(pData); }')
A('loc',M%'~Buffer_140AB1920() { if (pData) { IAllocator_415AEB00* p = GetAllocator(); p->Free(pData); } }')
A('fn',M%'~Buffer_140AB1920() { if (pData) Free(pData); }\n    static __forceinline void Free(void*& p) { GetAllocator()->Free(p); }')
P=list(zip(LAB,TEXTS)); TEXTS=[];LAB=[]
D0=HEAD+B
for l,x in [('a',D0)]+P[:3]: TEXTS.append('// iblis: eh:sc\n'+x);LAB.append('eh '+l)
