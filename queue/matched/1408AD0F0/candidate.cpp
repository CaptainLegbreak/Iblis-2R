extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long uint64_t;
struct Entry_1408AF5A0
{
    uint64_t nKey;                            // 0x00
    char unk0x08[0x18 - 0x08];
};
struct Array_1408AF5A0
{
    Entry_1408AF5A0* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Entry_1408AF5A0* sub_00000001408AF5A0(Array_1408AF5A0* pArray, const uint64_t* pKey);   // 0x00000001408AF5A0

struct RefCount_1408AD0F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_1408AD0F0
{
    void* pObject;                  // 0x00
    RefCount_1408AD0F0* pRep;       // 0x08
    Handle_1408AD0F0& operator=(const Handle_1408AD0F0& tOther);   // 0x0000000140170660
};

// The table entry: a key and a shared handle.
struct Slot_1408AD0F0
{
    uint64_t nKey;
    Handle_1408AD0F0 tHandle;   // 0x08
};

struct Owner_1408AD0F0
{
    char pad00[0x118];
    Array_1408AF5A0 tSlots;     // 0x118
};

inline void Reset_1408AD0F0(Handle_1408AD0F0* pHandle)
{
    *(void* volatile*)&pHandle->pObject = nullptr;
    // non-original: volatile read, keeps the load before the allocator call where the original has it
    RefCount_1408AD0F0* pRep = *(RefCount_1408AD0F0* volatile*)&pHandle->pRep;
    pHandle->pRep = nullptr;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

// Copies the handle stored under the key to *pResult, or empties *pResult.
// 0x00000001408AD0F0
void sub_00000001408AD0F0(Owner_1408AD0F0* pThis, uint64_t nKey, Handle_1408AD0F0* pResult)
{
    uint64_t nWanted = nKey;
    Array_1408AF5A0* pSlots = &pThis->tSlots;
    Slot_1408AD0F0* pEnd = reinterpret_cast<Slot_1408AD0F0*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the key is read
    Slot_1408AD0F0* pSlot = reinterpret_cast<Slot_1408AD0F0*>(sub_00000001408AF5A0(pSlots, &nKey));
    if (pSlot == pEnd || nWanted < pSlot->nKey)
    {
        Reset_1408AD0F0(pResult);
        return;
    }
    *pResult = pSlot->tHandle;
}

