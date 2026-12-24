extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Counts_1408B80B0
{
    void* pVtbl;                    // 0x00
    long volatile nUses;            // 0x08
    long nWeaks;                    // 0x0C
};

struct Weak_1408B80B0
{
    void* pObject;                  // 0x00
    Counts_1408B80B0* pCounts;      // 0x08
};

struct Shared_1408B80B0
{
    void* pObject;                  // 0x00
    Counts_1408B80B0* pCounts;      // 0x08

    Shared_1408B80B0(const Weak_1408B80B0& weak)
    {
        pObject = weak.pObject;
        Counts_1408B80B0* pBlock = weak.pCounts;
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
    ~Shared_1408B80B0();
};

typedef void (*Handler_1408B80B0)(void* pContext, Shared_1408B80B0 shared, int nValue);

struct Binding_1408B80B0
{
    char pad_0000[0x8];             // 0x00
    Handler_1408B80B0 pHandler;     // 0x08
    char pad_0010[0x8];             // 0x10
    void* pContext;                 // 0x18
};

// 0x00000001408B80B0
void sub_00000001408B80B0(Binding_1408B80B0* pBinding, const Weak_1408B80B0* pWeak, const int* pValue)
{
    int nValue = *pValue;
    pBinding->pHandler(pBinding->pContext, Shared_1408B80B0(*pWeak), nValue);
}
