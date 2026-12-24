// Sets a value on the target's matching item: finds the entry for the key, locks the weak reference to the target
// and, when the entry is enabled and the target is alive, gives the target item with the entry's id the entry's value,
// either at once (no duration) or as a goal with a rate of 1/duration.
#include <atomic>
#include <intrin.h>
#include <math.h>

#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140593D40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;  // 0x08
    volatile long nWeaks; // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
};

struct Item_140593D40
{
    char unk0x00[0x10];
    float fCurrent; // 0x10
    float fTarget;  // 0x14
    float fRate;    // 0x18
    int nId;        // 0x1C
    char unk0x20[0x48 - 0x20];
};

struct Target_140593D40
{
    char unk0x00[0x30];
    Item_140593D40* pItems;    // 0x30
    unsigned long long nItems; // 0x38
};

template <class T>
struct SharedPtr_140593D40
{
    T* pObject;
    RefCount_140593D40* pRep;

    ~SharedPtr_140593D40()
    {
        if (pRep && ((*(std::atomic<int>*)(&pRep->nUses))--) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

template <class T>
struct WeakPtr_140593D40
{
    T* pObject;
    RefCount_140593D40* pRep;

    SharedPtr_140593D40<T> Lock() const
    {
        SharedPtr_140593D40<T> tResult;
        tResult.pObject = nullptr;
        tResult.pRep = pRep;
        if (tResult.pRep)
        {
            if (tResult.pRep->IncrementIfNonZero())
                tResult.pObject = pObject;
            else
                tResult.pRep = nullptr;
        }
        return tResult;
    }
};

struct Entry_140593D40
{
    int nKey; // 0x00
    char unk0x04[0x08 - 0x04];
    float fValue; // 0x08
    char unk0x0C[0x0D - 0x0C];
    bool bEnabled; // 0x0D
    char unk0x0E[0x10 - 0x0E];
};

struct Owner_140593D40
{
    Entry_140593D40* pEntries;   // 0x00
    unsigned long long nEntries; // 0x08

    Entry_140593D40* FindEntry(const int& nKey)
    {
        for (Entry_140593D40 *pIt = pEntries, *pEnd = pEntries + nEntries; pIt != pEnd; ++pIt)
        {
            if (nKey == pIt->nKey)
                return pIt;
        }
        return nullptr;
    }

    char unk0x10[0x58 - 0x10];
    WeakPtr_140593D40<Target_140593D40> tTarget; // 0x58
};

// 0x0000000140593D40
void sub_0000000140593D40(Owner_140593D40* pOwner, const int& nKey, float fDuration)
{
    Entry_140593D40* pEntry = pOwner->FindEntry(nKey);

    SharedPtr_140593D40<Target_140593D40> tTarget = pOwner->tTarget.Lock();
    if (pEntry && pEntry->bEnabled && tTarget.pObject)
    {
        float& fRate = *(float*)&pOwner; fRate = fabsf(fDuration) > 1.17549435e-35f ? 1.0f / fDuration : 0.0f;
        const float fValue = pEntry->fValue;
        for (Item_140593D40 *pIt = tTarget.pObject->pItems, *pEnd = tTarget.pObject->pItems + tTarget.pObject->nItems; pIt != pEnd; ++pIt)
        {
            if (pIt->nId == pEntry->nKey)
            {
                pIt->fTarget = fValue;
                if (0.0f >= fRate)
                    pIt->fCurrent = fValue;
                else
                    pIt->fRate = fRate;
                break;
            }
        }
    }
}
