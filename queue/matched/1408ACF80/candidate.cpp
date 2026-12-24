extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long uint64_t;
struct Entry_1408AF6A0
{
    unsigned int nKey;                        // 0x00
    char unk0x04[0x18 - 0x04];
};
struct Array_1408AF6A0
{
    Entry_1408AF6A0* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Entry_1408AF6A0* sub_00000001408AF6A0(Array_1408AF6A0* pArray, const unsigned int* pKey);   // 0x00000001408AF6A0

struct RefCount_1408ACF80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_1408ACF80
{
    void* pObject;                  // 0x00
    RefCount_1408ACF80* pRep;       // 0x08
    Handle_1408ACF80& operator=(const Handle_1408ACF80& tOther);   // 0x0000000140170660
};

// The table entry: a key and a shared handle.
struct Slot_1408ACF80
{
    unsigned int nKey;
    unsigned int pad04;
    Handle_1408ACF80 tHandle;   // 0x08
};

struct Owner_1408ACF80
{
    char pad00[0xD8];
    Array_1408AF6A0 tSlots;     // 0xD8
};

inline void Reset_1408ACF80(Handle_1408ACF80* pHandle)
{
    *(void* volatile*)&pHandle->pObject = nullptr;
    // non-original: volatile read, keeps the load before the allocator call where the original has it
    RefCount_1408ACF80* pRep = *(RefCount_1408ACF80* volatile*)&pHandle->pRep;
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
// 0x00000001408ACF80
void sub_00000001408ACF80(Owner_1408ACF80* pThis, unsigned int nKey, Handle_1408ACF80* pResult)
{
    unsigned int nWanted = nKey;
    Array_1408AF6A0* pSlots = &pThis->tSlots;
    Slot_1408ACF80* pEnd = reinterpret_cast<Slot_1408ACF80*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the key is read
    Slot_1408ACF80* pSlot = reinterpret_cast<Slot_1408ACF80*>(sub_00000001408AF6A0(pSlots, &nKey));
    if (pSlot == pEnd || nWanted < pSlot->nKey)
    {
        Reset_1408ACF80(pResult);
        return;
    }
    *pResult = pSlot->tHandle;
}

