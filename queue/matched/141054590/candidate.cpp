// iblis: std:c++17
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_00000001405A5060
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
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_141054590 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_141054590(const Name_141054590* p)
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
__forceinline bool HasText_141054590(const Name_141054590* p)
{
    const char* pText = Data_141054590(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_141054590
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_141054590() : p(nullptr) {}
    __forceinline explicit Ref_141054590(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_141054590(const Ref_141054590& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_141054590()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
struct Node_141054590
{
    char unk0x00[0x18];
    Shared_00000001405A5060* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_141054590
{
    Node_141054590* pNode;                  // 0x00
    Name_141054590* pName;                  // 0x08
};
// The whole path of a name.
struct Whole_141054590 : Ref_141054590
{
    __forceinline Whole_141054590(const Path_141054590& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
            if (HasText_141054590(tPath.pName))
            {
                unsigned int nLength = tPath.pName->nLength & 0x3FFFFFFF;
                const char* pText = tPath.pName->aText;
                if (tPath.pName->nLength < 0)
                    pText = *(const char* const*)pText;
                sub_0000000140773F70(pText, nLength);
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

// Says nothing but its type.
struct Tag_141054590 {};
struct Result_141054590;
struct Target_141054590;
Result_141054590* sub_00000001410546A0(Target_141054590* pTarget, Result_141054590* pOut, void* pArg, const Ref_141054590* pRef, Tag_141054590 tTag, void* pArg5, void* pArg6);   // 0x00000001410546A0

// The same with the whole path of a name.
// 0x0000000141054590
Result_141054590* sub_0000000141054590(Target_141054590* pTarget, Result_141054590* pOut, void* pArg, const Path_141054590* pPath, void* pArg5, void* pArg6)
{
    Tag_141054590 tTag{};
    Whole_141054590 tWhole(*pPath);
    sub_00000001410546A0(pTarget, pOut, pArg, &tWhole, tTag, pArg5, pArg6);
    return pOut;
}
