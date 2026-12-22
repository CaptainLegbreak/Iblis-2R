extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long uint64_t;
struct Entry_140920B90
{
    uint64_t nKey;                            // 0x00
    char unk0x08[0x18 - 0x08];
};
struct Array_140920B90
{
    Entry_140920B90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Entry_140920B90* sub_0000000140920B90(Array_140920B90* pArray, const uint64_t* pKey);   // 0x0000000140920B90

struct RefCount_14091E6E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_14091E6E0
{
    void* pObject;                  // 0x00
    RefCount_14091E6E0* pRep;       // 0x08
    Handle_14091E6E0& operator=(const Handle_14091E6E0& tOther);   // 0x00000001401ADFB0
};

// The table entry: a key and a shared handle.
struct Slot_14091E6E0
{
    uint64_t nKey;
    Handle_14091E6E0 tHandle;   // 0x08
};

struct Owner_14091E6E0
{
    char pad00[0x118];
    Array_140920B90 tSlots;     // 0x118
};

inline void Reset_14091E6E0(Handle_14091E6E0* pHandle)
{
    *(void* volatile*)&pHandle->pObject = nullptr;
    // non-original: volatile read, keeps the load before the allocator call where the original has it
    RefCount_14091E6E0* pRep = *(RefCount_14091E6E0* volatile*)&pHandle->pRep;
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
// 0x000000014091E6E0
void sub_000000014091E6E0(Owner_14091E6E0* pThis, uint64_t nKey, Handle_14091E6E0* pResult)
{
    uint64_t nWanted = nKey;
    Array_140920B90* pSlots = &pThis->tSlots;
    Slot_14091E6E0* pEnd = reinterpret_cast<Slot_14091E6E0*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the key is read
    Slot_14091E6E0* pSlot = reinterpret_cast<Slot_14091E6E0*>(sub_0000000140920B90(pSlots, &nKey));
    if (pSlot == pEnd || nWanted < pSlot->nKey)
    {
        Reset_14091E6E0(pResult);
        return;
    }
    *pResult = pSlot->tHandle;
}

