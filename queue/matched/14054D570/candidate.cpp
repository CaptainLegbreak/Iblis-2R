#include <intrin.h>

struct Unit
{
    int type;                           // 0x000
    int classId;                        // 0x004
    char pad008[0x1B5];
    unsigned char tableIndex;           // 0x1BD
};

struct Linked_14006CB50
{
    char pad00[5];
    unsigned char nFlags;               // 0x05
};

struct RefCount_14054D570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

static __forceinline bool IncrementIfNonZero_14054D570(RefCount_14054D570* pRep)
{
    long nUses = pRep->nUses;
    while (nUses != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nUses + 1, nUses);
        if (nOld == nUses)
            return true;
        nUses = nOld;
    }
    return false;
}

struct Shared_14054D570
{
    void* pObject;                      // 0x00
    RefCount_14054D570* pRep;           // 0x08

    __forceinline Shared_14054D570(const Shared_14054D570& tOther)
    {
        RefCount_14054D570* pCount = tOther.pRep;
        pObject = tOther.pObject;
        pRep = pCount;
        if (pCount && !IncrementIfNonZero_14054D570(pCount))
            pObject = nullptr;
    }
    __forceinline ~Shared_14054D570()
    {
        RefCount_14054D570* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};



Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
extern long* g_0000000141E16A18;   // 0x0000000141E16A18
void sub_0000000140580C10(Shared_14054D570 tTarget, long** pChannel, int nRank);   // 0x0000000140580C10

// Posts a monster's rank (1 boss, 2 or 3 otherwise) for the entity the event names.
// 0x000000014054D570
void sub_000000014054D570(void* pUnused, Shared_14054D570 tTarget, Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return;
    Linked_14006CB50* pRecord = sub_000000014006CB50(pUnit->tableIndex, pUnit->classId);
    if (!pRecord)
        return;
    int nRank;
    if (pRecord->nFlags & 4)
        nRank = 1;
    else
        nRank = (pRecord->nFlags & 8) ? 3 : 2;
    sub_0000000140580C10(tTarget, &g_0000000141E16A18, nRank);
}
