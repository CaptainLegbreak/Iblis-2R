// Sets the timing of a registered id's slot on the owner's target: when the id's record is active and the target is
// alive, the slot takes the record's base value and either the scale 1/duration or, for a zero duration, the base as
// its rate.
#include <intrin.h>
#include <math.h>

struct RefCount_140602C10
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

struct Slot_140602C10
{
    char pad00[0x10];
    float fRate;                            // 0x10
    float fBase;                            // 0x14
    float fScale;                           // 0x18
    int nId;                                // 0x1C
    bool bPending;                          // 0x20
    char pad21[0x0F];
    void* pRequest;                         // 0x30
    char pad38[0x08];
    bool bRequested;                        // 0x40
    char pad41[0x07];
};

struct Target_140602C10
{
    char pad00[0x30];
    Slot_140602C10* pSlots;                 // 0x30
    unsigned long long nSlots;              // 0x38
};

struct Record_140602C10
{
    int nId;                                // 0x00
    char pad04[0x04];
    float fBase;                            // 0x08
    char pad0C[0x01];
    bool bActive;                           // 0x0D
    char pad0E[0x02];
};

struct SharedPtr_140602C10
{
    Target_140602C10* pObject;
    RefCount_140602C10* pRep;

    __forceinline ~SharedPtr_140602C10()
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

struct WeakPtr_140602C10
{
    Target_140602C10* pObject;
    RefCount_140602C10* pRep;

    __forceinline SharedPtr_140602C10 Lock() const
    {
        SharedPtr_140602C10 tShared;
        tShared.pObject = nullptr;
        RefCount_140602C10* pOtherRep = pRep;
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

struct Owner_140602C10
{
    Record_140602C10* pRecords;             // 0x00
    unsigned long long nRecords;            // 0x08
    char pad10[0x48];
    WeakPtr_140602C10 tTarget;              // 0x58

    void sub_0000000140602C10(const int* pId, float fDuration);

    Record_140602C10* FindRecord(const int* pId)
    {
        for (Record_140602C10* pIt = pRecords, *pEnd = pRecords + nRecords; pIt != pEnd; ++pIt)
        {
            if (*pId == pIt->nId)
                return pIt;
        }
        return nullptr;
    }
};

// 0x0000000140602C10
void Owner_140602C10::sub_0000000140602C10(const int* pId, float fDuration)
{
    Record_140602C10* pRecord = FindRecord(pId);

    SharedPtr_140602C10 tLocked = tTarget.Lock();
    if (pRecord && pRecord->bActive && tLocked.pObject)
    {
        float fScale = fabsf(fDuration) > 1.17549435e-35f ? 1.0f / fDuration : 0.0f;
        Slot_140602C10* pIt = tLocked.pObject->pSlots;
        Slot_140602C10* pEnd = pIt + tLocked.pObject->nSlots;
        float fBase = pRecord->fBase;
        for (; pIt != pEnd; ++pIt)
        {
            if (pIt->nId == pRecord->nId)
            {
                pIt->fBase = fBase;
                if (fScale <= 0.0f)
                    pIt->fRate = fBase;
                else
                    pIt->fScale = fScale;
                break;
            }
        }
    }
}
