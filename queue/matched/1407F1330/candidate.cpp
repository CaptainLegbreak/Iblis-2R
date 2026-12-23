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
struct Name_1407F1330 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1407F1330(const Name_1407F1330* p)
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
__forceinline bool HasText_1407F1330(const Name_1407F1330* p)
{
    const char* pText = Data_1407F1330(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct Ref_1407F1330
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_1407F1330() : p(nullptr) {}
    __forceinline explicit Ref_1407F1330(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407F1330(const Ref_1407F1330& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_1407F1330()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
struct Node_1407F1330
{
    char unk0x00[0x18];
    Shared_0000000140614050* pRef;          // 0x18
};
// A name, below a node or on its own.
struct Path_1407F1330
{
    Node_1407F1330* pNode;                  // 0x00
    Name_1407F1330* pName;                  // 0x08
};
// The whole path of a name.
struct Whole_1407F1330 : Ref_1407F1330
{
    __forceinline Whole_1407F1330(const Path_1407F1330& tPath)
    {
        if (tPath.pNode)
        {
            p = tPath.pNode->pRef;
            if (p)
                p->AddRef();
            if (HasText_1407F1330(tPath.pName))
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

struct Files_1407F1330
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30();
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68();
    virtual void v70(); virtual void v78();
    virtual bool Do(const Ref_1407F1330& tFrom, const Ref_1407F1330& tTo, bool bArg);   // 0x80

    bool sub_00000001407F1330(const Path_1407F1330& tFrom, const Path_1407F1330& tTo);
};

// The same with the whole paths of two names.
// 0x00000001407F1330
bool Files_1407F1330::sub_00000001407F1330(const Path_1407F1330& tFrom, const Path_1407F1330& tTo)
{
    Whole_1407F1330 tWholeFrom(tFrom);
    Whole_1407F1330 tWholeTo(tTo);
    return Do(tWholeFrom, tWholeTo, true);
}
