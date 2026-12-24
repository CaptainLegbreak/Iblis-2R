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
struct Name_1410551C0 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1410551C0(const Name_1410551C0* p)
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
__forceinline bool HasText_1410551C0(const Name_1410551C0* p)
{
    const char* pText = Data_1410551C0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_1410551C0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_1410551C0() : p(nullptr) {}
    __forceinline explicit Ref_1410551C0(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1410551C0(const Ref_1410551C0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1410551C0()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
struct Node_1410551C0
{
    char unk0x00[0x18];
    Shared_00000001405A5060* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_1410551C0
{
    Node_1410551C0* pNode;                  // 0x00
    Name_1410551C0* pName;                  // 0x08
};
// The whole path of a name.
struct Whole_1410551C0 : Ref_1410551C0
{
    __forceinline Whole_1410551C0(const Path_1410551C0& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
            if (HasText_1410551C0(tPath.pName))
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

struct Loader_1410551C0
{
    virtual void v00();
    virtual void v08();
    virtual Ref_1410551C0 Load(const Ref_1410551C0& tRef, int nArg, bool bMake);   // 0x10
};
// Something loaded, whose contents follow the count.
struct Loaded_1410551C0 : Shared_00000001405A5060
{
    int aContents[1];                       // 0x10
};
// What was loaded.
__forceinline const void* Contents_1410551C0(const Ref_1410551C0& t)
{
    const Loaded_1410551C0* p = static_cast<const Loaded_1410551C0*>(t.p);
    return p->aContents;
}
struct Owner_141054FC0
{
    void Clear();                           // 0x0000000141054FC0
};
struct Reader_1410551C0
{
    virtual void v00();
    virtual bool Read(const void* pContents, void* pArg);   // 0x08
};

// Reads what a path names, making it when it isn't there; empties the reader when there is nothing to read.
// 0x00000001410551C0
bool sub_00000001410551C0(Reader_1410551C0* pReader, Loader_1410551C0* pLoader, const Path_1410551C0& tPath, void* pArg)
{
    Ref_1410551C0 tLoaded = pLoader->Load(Whole_1410551C0(tPath), 0, true);
    if (tLoaded.p)
        return pReader->Read(Contents_1410551C0(tLoaded), pArg);
    reinterpret_cast<Owner_141054FC0*>(pReader)->Clear();
    return false;
}
