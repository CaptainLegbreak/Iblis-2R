extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Entry_140920C00
{
    unsigned int nKey;
    unsigned int nSubKey;
    unsigned int nValue;
    unsigned int unk0x0C;
    unsigned long long unk0x10;
};

struct Array_140920C00
{
    Entry_140920C00* pData;
    unsigned long long nCount;
};

Entry_140920C00* sub_0000000140920C00(Array_140920C00* pArray, const Entry_140920C00* pKey);   // 0x0000000140920C00

struct RefCount_14091E620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_14091E620
{
    void* pObject;                  // 0x00
    RefCount_14091E620* pRep;       // 0x08
    Handle_14091E620& operator=(const Handle_14091E620& tOther);   // 0x00000001401ADFB0
};

// The table entry: two unsigned keys and a shared handle.
struct Slot_14091E620
{
    unsigned int nKey;
    unsigned int nSubKey;
    Handle_14091E620 tHandle;   // 0x08
};

struct Key_14091E620
{
    unsigned int nKey;
    unsigned int nSubKey;
};

struct Owner_14091E620
{
    char pad00[0xF8];
    Array_140920C00 tSlots;     // 0xF8
};

// 0x000000014091E620
void sub_000000014091E620(Owner_14091E620* pThis, unsigned int nKey, unsigned int nSubKey, Handle_14091E620* pResult)
{
    [pThis, &nKey, &nSubKey, &pResult]() mutable -> void
    {
    Array_140920C00* pSlots = &pThis->tSlots;
    Key_14091E620 tKey = { nKey, nSubKey };
    Slot_14091E620* pEnd = reinterpret_cast<Slot_14091E620*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the two keys are read
    Slot_14091E620* pSlot = reinterpret_cast<Slot_14091E620*>(sub_0000000140920C00(pSlots, reinterpret_cast<const Entry_140920C00*>(&tKey)));
    if (pSlot != pEnd && !(nKey < pSlot->nKey || (!(pSlot->nKey < nKey) && nSubKey < pSlot->nSubKey)))
    {
        *pResult = pSlot->tHandle;
        return;
    }
    pResult->pObject = nullptr;
    RefCount_14091E620* pRep = pResult->pRep;
    pResult->pRep = nullptr;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}();
}
