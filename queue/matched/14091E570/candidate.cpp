extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long uint64_t;
struct Entry_140920C90
{
    unsigned int nKey;                        // 0x00
    char unk0x04[0x18 - 0x04];
};
struct Array_140920C90
{
    Entry_140920C90* pData;                 // 0x00
    uint64_t nCount;                        // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Entry_140920C90* sub_0000000140920C90(Array_140920C90* pArray, const unsigned int* pKey);   // 0x0000000140920C90

struct RefCount_14091E570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_14091E570
{
    void* pObject;                  // 0x00
    RefCount_14091E570* pRep;       // 0x08
    Handle_14091E570& operator=(const Handle_14091E570& tOther);   // 0x00000001401ADFB0
};

// The table entry: a key and a shared handle.
struct Slot_14091E570
{
    unsigned int nKey;
    unsigned int pad04;
    Handle_14091E570 tHandle;   // 0x08
};

struct Owner_14091E570
{
    char pad00[0xD8];
    Array_140920C90 tSlots;     // 0xD8
};

inline void Reset_14091E570(Handle_14091E570* pHandle)
{
    *(void* volatile*)&pHandle->pObject = nullptr;
    // non-original: volatile read, keeps the load before the allocator call where the original has it
    RefCount_14091E570* pRep = *(RefCount_14091E570* volatile*)&pHandle->pRep;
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
// 0x000000014091E570
void sub_000000014091E570(Owner_14091E570* pThis, unsigned int nKey, Handle_14091E570* pResult)
{
    unsigned int nWanted = nKey;
    Array_140920C90* pSlots = &pThis->tSlots;
    Slot_14091E570* pEnd = reinterpret_cast<Slot_14091E570*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the key is read
    Slot_14091E570* pSlot = reinterpret_cast<Slot_14091E570*>(sub_0000000140920C90(pSlots, &nKey));
    if (pSlot == pEnd || nWanted < pSlot->nKey)
    {
        Reset_14091E570(pResult);
        return;
    }
    *pResult = pSlot->tHandle;
}

