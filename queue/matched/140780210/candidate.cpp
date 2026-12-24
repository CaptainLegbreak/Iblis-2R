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
struct Name_140780210 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140780210(const Name_140780210* p)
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
__forceinline bool HasText_140780210(const Name_140780210* p)
{
    const char* pText = Data_140780210(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_140780210
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_140780210() : p(nullptr) {}
    __forceinline explicit Ref_140780210(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140780210(const Ref_140780210& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140780210()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
struct Node_140780210
{
    char unk0x00[0x18];
    Shared_00000001405A5060* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_140780210
{
    Node_140780210* pNode;                  // 0x00
    Name_140780210* pName;                  // 0x08
};
// The whole path of a name.
struct Whole_140780210 : Ref_140780210
{
    __forceinline Whole_140780210(const Path_140780210& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
            if (HasText_140780210(tPath.pName))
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

struct Files_140780210
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual void v70(); virtual void v78();
    virtual bool Do(const Ref_140780210& tFrom, const Ref_140780210& tTo, bool bArg);   // 0x80

    bool sub_0000000140780210(const Path_140780210& tFrom, const Path_140780210& tTo);
};

// The same with the whole paths of two names.
// 0x0000000140780210
bool Files_140780210::sub_0000000140780210(const Path_140780210& tFrom, const Path_140780210& tTo)
{
    Whole_140780210 tWholeFrom(tFrom);
    Whole_140780210 tWholeTo(tTo);
    return Do(tWholeFrom, tWholeTo, true);
}
