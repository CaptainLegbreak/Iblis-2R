// Releases the hold that a registered id has on the owner's target: finds the id's record and, when it is active and
// the target is still alive, clears the matching slot's binding and turns off its pending request.
#include <intrin.h>

struct RefCount_140593B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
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

struct Slot_140593B00
{
    char pad00[0x10];
    void* pBinding;                         // 0x10
    char pad18[0x04];
    int nId;                                // 0x1C
    bool bPending;                          // 0x20
    char pad21[0x0F];
    void* pRequest;                         // 0x30
    char pad38[0x08];
    bool bRequested;                        // 0x40
    char pad41[0x07];
};

struct Target_140593B00
{
    char pad00[0x30];
    Slot_140593B00* pSlots;                 // 0x30
    unsigned long long nSlots;              // 0x38
};

struct Record_140593B00
{
    int nId;                                // 0x00
    char pad04[0x09];
    bool bActive;                           // 0x0D
    char pad0E[0x02];
};

struct SharedPtr_140593B00
{
    Target_140593B00* pObject;
    RefCount_140593B00* pRep;

    __forceinline ~SharedPtr_140593B00()
    {
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

struct WeakPtr_140593B00
{
    Target_140593B00* pObject;
    RefCount_140593B00* pRep;

    __forceinline SharedPtr_140593B00 Lock() const
    {
        SharedPtr_140593B00 tShared;
        tShared.pObject = nullptr;
        RefCount_140593B00* pOtherRep = pRep;
        tShared.pRep = pOtherRep;
        if (pOtherRep)
        {
            if (pOtherRep->IncrefNz())
                tShared.pObject = pObject;
            else
                tShared.pRep = nullptr;
        }
        return tShared;
    }
};

struct Owner_140593B00
{
    Record_140593B00* pRecords;             // 0x00
    unsigned long long nRecords;            // 0x08
    char pad10[0x48];
    WeakPtr_140593B00 tTarget;              // 0x58

    void sub_0000000140593B00(const int* pId);

    Record_140593B00* FindRecord(const int* pId)
    {
        for (Record_140593B00* pIt = pRecords, *pEnd = pRecords + nRecords; pIt != pEnd; ++pIt)
        {
            if (*pId == pIt->nId)
                return pIt;
        }
        return nullptr;
    }
};

// 0x0000000140593B00
void Owner_140593B00::sub_0000000140593B00(const int* pId)
{
    Record_140593B00* pRecord = FindRecord(pId);

    SharedPtr_140593B00 tLocked = tTarget.Lock();
    if (pRecord && pRecord->bActive && tLocked.pObject)
    {
        for (Slot_140593B00* pIt = tLocked.pObject->pSlots, *pEnd = pIt + tLocked.pObject->nSlots; pIt != pEnd; ++pIt)
        {
            if (pIt->nId == pRecord->nId)
            {
                pIt->pBinding = nullptr;
                break;
            }
        }
        for (Slot_140593B00* pIt = tLocked.pObject->pSlots, *pEnd = pIt + tLocked.pObject->nSlots; pIt != pEnd; ++pIt)
        {
            if (pIt->nId == pRecord->nId)
            {
                if (pIt->bPending)
                {
                    pIt->bRequested = false;
                    pIt->pRequest = nullptr;
                    pIt->bPending = false;
                }
                break;
            }
        }
    }
}
