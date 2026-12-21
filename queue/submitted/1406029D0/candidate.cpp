// Releases the hold that a registered id has on the owner's target: finds the id's record and, when it is active and
// the target is still alive, clears the matching slot's binding and turns off its pending request.
#include <intrin.h>

struct RefCount_1406029D0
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

struct Slot_1406029D0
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

struct Target_1406029D0
{
    char pad00[0x30];
    Slot_1406029D0* pSlots;                 // 0x30
    unsigned long long nSlots;              // 0x38
};

struct Record_1406029D0
{
    int nId;                                // 0x00
    char pad04[0x09];
    bool bActive;                           // 0x0D
    char pad0E[0x02];
};

struct SharedPtr_1406029D0
{
    Target_1406029D0* pObject;
    RefCount_1406029D0* pRep;

    __forceinline ~SharedPtr_1406029D0()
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

struct WeakPtr_1406029D0
{
    Target_1406029D0* pObject;
    RefCount_1406029D0* pRep;

    __forceinline SharedPtr_1406029D0 Lock() const
    {
        SharedPtr_1406029D0 tShared;
        tShared.pObject = nullptr;
        RefCount_1406029D0* pOtherRep = pRep;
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

struct Owner_1406029D0
{
    Record_1406029D0* pRecords;             // 0x00
    unsigned long long nRecords;            // 0x08
    char pad10[0x48];
    WeakPtr_1406029D0 tTarget;              // 0x58

    void sub_00000001406029D0(const int* pId);

    Record_1406029D0* FindRecord(const int* pId)
    {
        for (Record_1406029D0* pIt = pRecords, *pEnd = pRecords + nRecords; pIt != pEnd; ++pIt)
        {
            if (*pId == pIt->nId)
                return pIt;
        }
        return nullptr;
    }
};

// 0x00000001406029D0
void Owner_1406029D0::sub_00000001406029D0(const int* pId)
{
    Record_1406029D0* pRecord = FindRecord(pId);

    SharedPtr_1406029D0 tLocked = tTarget.Lock();
    if (pRecord && pRecord->bActive && tLocked.pObject)
    {
        for (Slot_1406029D0* pIt = tLocked.pObject->pSlots, *pEnd = pIt + tLocked.pObject->nSlots; pIt != pEnd; ++pIt)
        {
            if (pIt->nId == pRecord->nId)
            {
                pIt->pBinding = nullptr;
                break;
            }
        }
        for (Slot_1406029D0* pIt = tLocked.pObject->pSlots, *pEnd = pIt + tLocked.pObject->nSlots; pIt != pEnd; ++pIt)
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
