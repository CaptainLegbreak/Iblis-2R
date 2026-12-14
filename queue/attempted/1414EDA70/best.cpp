extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Counts_1414EDA70
{
    void* pVTable;                          // 0x00
    long volatile nUses;                    // 0x08
};

struct Shared_1414EDA70
{
    void* pObject;                          // 0x00
    Counts_1414EDA70* pCounts;              // 0x08
};

struct Source_1414EDA70
{
    char unk0x000[0x1F8];
    void* pObject;                          // 0x1F8
    Counts_1414EDA70* pCounts;              // 0x200

    void Lock(Shared_1414EDA70* pResult) const;
};

struct Owner_1414EDA70
{
    char unk0x00[0x18];
    Source_1414EDA70* pSource;              // 0x18
};

inline void Source_1414EDA70::Lock(Shared_1414EDA70* pResult) const
{
    const Source_1414EDA70* pSource = this;
    void* pObject = pSource->pObject;
    Counts_1414EDA70* pCounts = pSource->pCounts;
    pResult->pObject = pObject;
    pResult->pCounts = pCounts;
    if (pCounts)
    {
        long nCount = pCounts->nUses;
        for (;;)
        {
            if (nCount == 0)
            {
                pResult->pObject = nullptr;
                break;
            }
            long nOld = _InterlockedCompareExchange(&pCounts->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                break;
            nCount = nOld;
        }
    }
}

// Makes sure the object exists, then returns a shared reference to it locked from the weak one (empty if expired).
// 0x00000001414EDA70
Shared_1414EDA70* sub_00000001414EDA70(Owner_1414EDA70* pOwner, Shared_1414EDA70* pResult)
{
    if (!pOwner->pSource->pObject)
    {
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
    }
    pOwner->pSource->Lock(pResult);
    return pResult;
}
