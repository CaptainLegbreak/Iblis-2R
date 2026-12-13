extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Counts_140929680
{
    void* pVtbl;                    // 0x00
    long volatile nUses;            // 0x08
    long nWeaks;                    // 0x0C
};

struct Weak_140929680
{
    void* pObject;                  // 0x00
    Counts_140929680* pCounts;      // 0x08
};

struct Shared_140929680
{
    void* pObject;                  // 0x00
    Counts_140929680* pCounts;      // 0x08

    Shared_140929680(const Weak_140929680& weak)
    {
        pObject = weak.pObject;
        Counts_140929680* pBlock = weak.pCounts;
        pCounts = pBlock;
        if (pBlock)
        {
            long nUses = pBlock->nUses;
            while (nUses != 0)
            {
                long nPrevious = _InterlockedCompareExchange(&pBlock->nUses, nUses + 1, nUses);
                if (nPrevious == nUses)
                {
                    return;
                }
                nUses = nPrevious;
            }
            pObject = nullptr;
        }
    }
    ~Shared_140929680();
};

typedef void (*Handler_140929680)(void* pContext, Shared_140929680 shared, int nValue);

struct Binding_140929680
{
    char pad_0000[0x8];             // 0x00
    Handler_140929680 pHandler;     // 0x08
    char pad_0010[0x8];             // 0x10
    void* pContext;                 // 0x18
};

// 0x0000000140929680
void sub_0000000140929680(Binding_140929680* pBinding, const Weak_140929680* pWeak, const int* pValue)
{
    int nValue = *pValue;
    pBinding->pHandler(pBinding->pContext, Shared_140929680(*pWeak), nValue);
}
