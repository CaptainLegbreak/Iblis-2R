extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14150EA70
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
template <class T> struct Shared_14150EA70
{
    T* p;                                   // 0x00
    RefCount_14150EA70* pRep;               // 0x08

    __forceinline Shared_14150EA70(const Shared_14150EA70& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            p = nullptr;
    }
};

struct Source_14150EA70
{
    virtual void Slot0();
    virtual int GetCount();                 // 0x08
};

struct Tree_14150EA70
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    char nColor;                            // 0x18
    unsigned long long nCount;              // 0x20

    Tree_14150EA70() : pRoot(nullptr), pLeftmost(this), pRightmost(this), nColor(0), nCount(0) {}
};

struct Object_1414E3A90;
struct Name_1414E3A90;
struct sub_00000001414E3680;
Object_1414E3A90* sub_00000001414E3A90(Object_1414E3A90* pThis, const Name_1414E3A90* pName, const sub_00000001414E3680* pTree, int nCount);   // 0x00000001414E3A90

struct Options_14150EA70
{
    char a00[0x80];

    __forceinline Options_14150EA70(const Name_1414E3A90* pName, const sub_00000001414E3680* pTree, int nCount)
    {
        sub_00000001414E3A90((Object_1414E3A90*)this, pName, pTree, nCount);
    }
};

extern const char g_000000014181F300[];   // 0x000000014181F300

struct Base_14150EA70
{
    const void* pVtbl;                      // 0x00
    Base_14150EA70(const void* p) : pVtbl(p) {}
};

struct Object_14150EA70 : Base_14150EA70
{
    Tree_14150EA70 tTree;                   // 0x08
    Shared_14150EA70<Source_14150EA70> tSource;   // 0x30
    Options_14150EA70 tOptions;             // 0x40
    void* pC0;                              // 0xC0
    Shared_14150EA70<void> tC8;             // 0xC8

    Object_14150EA70(const Name_1414E3A90* pName, const sub_00000001414E3680* pTree, void* p, const Shared_14150EA70<void>& tOther, const Shared_14150EA70<Source_14150EA70>& tSourceIn);
};

// 0x000000014150EA70
Object_14150EA70::Object_14150EA70(const Name_1414E3A90* pName, const sub_00000001414E3680* pTree, void* p, const Shared_14150EA70<void>& tOther, const Shared_14150EA70<Source_14150EA70>& tSourceIn)
    : Base_14150EA70(g_000000014181F300), tSource(tSourceIn), tOptions(pName, pTree, tSourceIn.p->GetCount()), pC0(p), tC8(tOther)
{
}
