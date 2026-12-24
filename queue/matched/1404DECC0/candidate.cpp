#include <intrin.h>

struct Unit
{
    int type;                           // 0x000
    int classId;                        // 0x004
    char pad008[0x1B5];
    unsigned char tableIndex;           // 0x1BD
};

struct Linked_140067150
{
    char pad00[5];
    unsigned char nFlags;               // 0x05
};

struct RefCount_1404DECC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

static __forceinline bool IncrementIfNonZero_1404DECC0(RefCount_1404DECC0* pRep)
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

struct Shared_1404DECC0
{
    void* pObject;                      // 0x00
    RefCount_1404DECC0* pRep;           // 0x08

    __forceinline Shared_1404DECC0(const Shared_1404DECC0& tOther)
    {
        RefCount_1404DECC0* pCount = tOther.pRep;
        pObject = tOther.pObject;
        pRep = pCount;
        if (pCount && !IncrementIfNonZero_1404DECC0(pCount))
            pObject = nullptr;
    }
    __forceinline ~Shared_1404DECC0()
    {
        RefCount_1404DECC0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};



Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
extern long* g_0000000141D27798;   // 0x0000000141D27798
void sub_0000000140512200(Shared_1404DECC0 tTarget, long** pChannel, int nRank);   // 0x0000000140512200

// Posts a monster's rank (1 boss, 2 or 3 otherwise) for the entity the event names.
// 0x00000001404DECC0
void sub_00000001404DECC0(void* pUnused, Shared_1404DECC0 tTarget, Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return;
    Linked_140067150* pRecord = sub_0000000140067150(pUnit->tableIndex, pUnit->classId);
    if (!pRecord)
        return;
    int nRank;
    if (pRecord->nFlags & 4)
        nRank = 1;
    else
        nRank = (pRecord->nFlags & 8) ? 3 : 2;
    sub_0000000140512200(tTarget, &g_0000000141D27798, nRank);
}
