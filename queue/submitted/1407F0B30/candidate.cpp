// iblis: std:c++17
#include <atomic>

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
struct Name_1407F0B30 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1407F0B30(const Name_1407F0B30* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_1407F0B30(const Name_1407F0B30* p)
{
    const char* pText = Data_1407F0B30(p);
    int nHas = 0;
    const bool bHas = pText && *pText;
    if (bHas)
        nHas = 1;
    return nHas != 0;
}

struct Ref_1407F0B30
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_1407F0B30() : p(nullptr) {}
    __forceinline explicit Ref_1407F0B30(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407F0B30(const Ref_1407F0B30& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407F0B30()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
struct Node_1407F0B30
{
    char unk0x00[0x18];
    Shared_0000000140614050* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_1407F0B30
{
    Node_1407F0B30* pNode;                  // 0x00
    Name_1407F0B30* pName;                  // 0x08
};
// The whole path of a name.
struct Whole_1407F0B30 : Ref_1407F0B30
{
    __forceinline Whole_1407F0B30(const Path_1407F0B30& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
            if (HasText_1407F0B30(tPath.pName))
            {
                unsigned int nLength = tPath.pName->nLength & 0x3FFFFFFF;
                const char* pText = tPath.pName->aText;
                if (tPath.pName->nLength < 0)
                    pText = *(const char* const*)pText;
                sub_00000001407E5090(pText, nLength);
            }
        }
        else
        {
            p = tPath.pName;
            if (p)
                p->AddRef();
        }
    }
};

struct Loader_1407F0B30
{
    virtual void v00();
    virtual void v08();
    virtual Ref_1407F0B30 Load(const Ref_1407F0B30& tRef, int nArg, bool bMake);   // 0x10

    Ref_1407F0B30 sub_00000001407F0B30(const Path_1407F0B30& tPath, int nArg);
};

// Loads what a path names, making it when it isn't there. Nothing for an empty name.
// 0x00000001407F0B30
Ref_1407F0B30 Loader_1407F0B30::sub_00000001407F0B30(const Path_1407F0B30& tPath, int nArg)
{
    if (HasText_1407F0B30(tPath.pName))
        return Load(Whole_1407F0B30(tPath), nArg, true);
    return Ref_1407F0B30();
}
