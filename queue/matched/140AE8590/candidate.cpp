// Starts a request for a record: when the record has no key yet, gives it one, makes a pooled copy of it and indexes the
// copy; then adds the record's key to the chosen side's waiting set and arms that side once. Returns whether it armed it.
#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) int ResetEvent(void* hEvent);

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

struct Entry_140ACC680;
struct InsertResult_140AE1D90
{
    Entry_140ACC680* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};

struct HashMap_140AE1D90
{
    InsertResult_140AE1D90* Insert(InsertResult_140AE1D90* pResult, const unsigned long long& rKey);   // 0x0000000140AE1D90
};

struct Index_140AB4460;
struct InsertResult_140AE9F00;
InsertResult_140AE9F00* sub_0000000140AE9F00(Index_140AB4460* self, InsertResult_140AE9F00* pResult, const unsigned long long* pKey, const unsigned long long* pValue);   // 0x0000000140AE9F00

struct Waiter_140AE8590
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    char unk0x18[0x28 - 0x18];
    int n28;                                // 0x28
    bool b2C;                               // 0x2C
    char unk0x2D[1];
    bool bArmed;                            // 0x2E
    char unk0x2F[0x38 - 0x2F];
    HashMap_140AE1D90 tKeys;                // 0x38
    char unk0x39[0x68 - 0x39];
    void* hEvent;                           // 0x68
};

struct Side_140AE8590
{
    char unk0x00[0x08];
    void* p08;                              // 0x08
    char unk0x10[0x20 - 0x10];
    Waiter_140AE8590* pWaiter;              // 0x20
    char unk0x28[0x40 - 0x28];
};

struct Inner_140AE8590
{
    char unk0x00[0x18];
    void* p18;                              // 0x18
};

struct Record_140AE98B0
{
    unsigned long long nKey;                // 0x00
    char unk0x08[0x10 - 0x08];
    Inner_140AE8590* pInner;                // 0x10
    char unk0x18[0x28 - 0x18];
    Side_140AE8590 tFirst;                  // 0x28
    Side_140AE8590 tSecond;                 // 0x68

    Record_140AE98B0(const Record_140AE98B0& tOther);   // 0x0000000140AE98B0
};

struct Manager_140AE8590
{
    char unk0x000[0x38];
    _RTL_SRWLOCK tIndexLock;                // 0x38
    char unk0x040[0x48 - 0x40];
    Index_140AB4460* pIndexDummy;           // 0x48 (the index object starts here)
    char unk0x050[0xA8 - 0x50];
    char tPool[0x140 - 0xA8];               // 0xA8
    _RTL_SRWLOCK tPoolLock;                 // 0x140
};

#include <new>

// 0x0000000140AE8590
bool sub_0000000140AE8590(Manager_140AE8590* pThis, Record_140AE98B0* pRecord, Side_140AE8590* pSide, Record_140AE98B0** ppCopy, const unsigned long long* pKey)
{
    Record_140AE98B0* pTarget = *ppCopy ? *ppCopy : pRecord;
    const bool bFirst = pSide == &pRecord->tFirst;
    void* pInnerValue = pTarget->pInner->p18;
    Side_140AE8590* pTargetSide = bFirst ? &pTarget->tFirst : &pTarget->tSecond;
    void* pValue = pTargetSide->p08;
    Waiter_140AE8590* pWaiter = pTargetSide->pWaiter;
    if (!pWaiter)
        return false;

    InsertResult_140AE1D90 tInserted;
    if (!pTarget->nKey)
    {
        pRecord->nKey = *pKey;
        AcquireSRWLockExclusive(&pThis->tPoolLock);
        void* pMemory = sub_0000000140B4DC60(reinterpret_cast<sub_0000000140B4D810_Object*>(pThis->tPool));
        ReleaseSRWLockExclusive(&pThis->tPoolLock);
        *ppCopy = new (pMemory) Record_140AE98B0(*pRecord);
        AcquireSRWLockExclusive(&pThis->tIndexLock);
        sub_0000000140AE9F00(reinterpret_cast<Index_140AB4460*>(&pThis->pIndexDummy), reinterpret_cast<InsertResult_140AE9F00*>(&tInserted),
                             &(*ppCopy)->nKey, reinterpret_cast<const unsigned long long*>(ppCopy));
        ReleaseSRWLockExclusive(&pThis->tIndexLock);
        pTarget = *ppCopy;
    }

    pWaiter->tKeys.Insert(&tInserted, pTarget->nKey);
    if (pWaiter->bArmed)
        return false;
    pWaiter->p08 = pInnerValue;
    pWaiter->p10 = pValue;
    pWaiter->n28 = 0;
    pWaiter->b2C = true;
    pWaiter->bArmed = true;
    ResetEvent(pWaiter->hEvent);
    return true;
}
