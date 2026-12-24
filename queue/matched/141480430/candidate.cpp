extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_141480430
{
    void** pVtbl;
    volatile long nUses;                    // 0x08
    long nWeaks;                            // 0x0C

    __forceinline bool TryAddRef()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared pointer; copying one whose count has already gone to 0 leaves the pointer empty.
template <class T> struct Shared_141480430
{
    T* p;                                   // 0x00
    RefCount_141480430* pRep;               // 0x08

    __forceinline Shared_141480430(const Shared_141480430& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            p = nullptr;
    }
};

struct Source_141480430
{
    virtual void Slot0();
    virtual int GetCount();                 // 0x08
};

struct Tree_141480430
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    char nColor;                            // 0x18
    unsigned long long nCount;              // 0x20

    Tree_141480430() : pRoot(nullptr), pLeftmost(this), pRightmost(this), nColor(0), nCount(0) {}
};

struct Object_141455460;
struct Name_141455460;
struct sub_0000000141455050;
Object_141455460* sub_0000000141455460(Object_141455460* pThis, const Name_141455460* pName, const sub_0000000141455050* pTree, int nCount);   // 0x0000000141455460

struct Options_141480430
{
    char a00[0x80];

    __forceinline Options_141480430(const Name_141455460* pName, const sub_0000000141455050* pTree, int nCount)
    {
        sub_0000000141455460((Object_141455460*)this, pName, pTree, nCount);
    }
};

extern const char g_0000000141732600[];   // 0x0000000141732600

struct Base_141480430
{
    const void* pVtbl;                      // 0x00
    Base_141480430(const void* p) : pVtbl(p) {}
};

struct Object_141480430 : Base_141480430
{
    Tree_141480430 tTree;                   // 0x08
    Shared_141480430<Source_141480430> tSource;   // 0x30
    Options_141480430 tOptions;             // 0x40
    void* pC0;                              // 0xC0
    Shared_141480430<void> tC8;             // 0xC8

    Object_141480430(const Name_141455460* pName, const sub_0000000141455050* pTree, void* p, const Shared_141480430<void>& tOther, const Shared_141480430<Source_141480430>& tSourceIn);
};

// 0x0000000141480430
Object_141480430::Object_141480430(const Name_141455460* pName, const sub_0000000141455050* pTree, void* p, const Shared_141480430<void>& tOther, const Shared_141480430<Source_141480430>& tSourceIn)
    : Base_141480430(g_0000000141732600), tSource(tSourceIn), tOptions(pName, pTree, tSourceIn.p->GetCount()), pC0(p), tC8(tOther)
{
}
