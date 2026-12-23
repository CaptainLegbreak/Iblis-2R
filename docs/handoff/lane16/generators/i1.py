import itertools,sys; sys.path.insert(0,'/root/s/tx'); from has import H
V='1407F0B30'
SH='''#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_@ : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
'''.replace('@',V)+H(V,'Name_'+V,tx='p->aText')+'''
struct Ref_@
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_@() : p(nullptr) {}
    __forceinline explicit Ref_@(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_@(const Ref_@& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_@()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
struct Node_@
{
    char unk0x00[0x18];
    Shared_0000000140614050* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_@
{
    Node_@* pNode;                  // 0x00
    Name_@* pName;                  // 0x08
};
@M@
struct Loader_@
{
    virtual void v00();
    virtual void v08();
    virtual Ref_@ Load(const Ref_@& tRef, int nArg, bool bMake);   // 0x10

    Ref_@ sub_0000000@(const Path_@& tPath, int nArg);
};
'''.replace('sub_0000000@','sub_0000000'+V)
APP='''        if (HasText_@(tPath.pName))
        {
            unsigned int nLength = tPath.pName->nLength & 0x3FFFFFFF;
            const char* pText = tPath.pName->aText;
            if (tPath.pName->nLength < 0)
                pText = *(const char* const*)pText;
            tRef.sub_00000001407E5090(pText, nLength);
        }
'''
MK={'val':'''// The whole path of a name.
__forceinline Ref_@ Whole_@(const Path_@& tPath)
{
    if (tPath.pNode)
    {
        Ref_@ tRef(tPath.pNode->pRef);
'''+APP+'''        return tRef;
    }
    return Ref_@(tPath.pName);
}
''','obj':'''// The whole path of a name.
struct Whole_@ : Ref_@
{
    __forceinline Whole_@(const Path_@& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
    '''+APP.replace('\n    ','\n        ').replace('tRef.','')+'''        }
        else
        {
            p = tPath.pName;
            if (p)
                p->AddRef();
        }
    }
};
'''}
BODY={'t':'''
// Loads what a path names, making it when it isn't there. Nothing for an empty name.
// 0x0000000@V
Ref_@ Loader_@::sub_0000000@V(const Path_@& tPath, int nArg)
{
    if (HasText_@(tPath.pName))
        return Load(Whole_@(tPath), nArg, true);
    return Ref_@();
}
''','n':'''
// Loads what a path names, making it when it isn't there. Nothing for an empty name.
// 0x0000000@V
Ref_@ Loader_@::sub_0000000@V(const Path_@& tPath, int nArg)
{
    if (!HasText_@(tPath.pName))
        return Ref_@();
    return Load(Whole_@(tPath), nArg, true);
}
'''}
def gen():
    for std,(mk,m),(bk,b) in itertools.product(('// iblis: std:c++17\n',''),MK.items(),BODY.items()):
        yield ('17' if std else '14')+mk+bk,(std+SH.replace('@M@',m)+b).replace('@V',V).replace('@',V)
