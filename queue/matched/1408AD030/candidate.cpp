extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Entry_1408AF610
{
    unsigned int nKey;
    unsigned int nSubKey;
    unsigned int nValue;
    unsigned int unk0x0C;
    unsigned long long unk0x10;
};

struct Array_1408AF610
{
    Entry_1408AF610* pData;
    unsigned long long nCount;
};

Entry_1408AF610* sub_00000001408AF610(Array_1408AF610* pArray, const Entry_1408AF610* pKey);   // 0x00000001408AF610

struct RefCount_1408AD030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_1408AD030
{
    void* pObject;                  // 0x00
    RefCount_1408AD030* pRep;       // 0x08
    Handle_1408AD030& operator=(const Handle_1408AD030& tOther);   // 0x0000000140170660
};

// The table entry: two unsigned keys and a shared handle.
struct Slot_1408AD030
{
    unsigned int nKey;
    unsigned int nSubKey;
    Handle_1408AD030 tHandle;   // 0x08
};

struct Key_1408AD030
{
    unsigned int nKey;
    unsigned int nSubKey;
};

struct Owner_1408AD030
{
    char pad00[0xF8];
    Array_1408AF610 tSlots;     // 0xF8
};

// 0x00000001408AD030
void sub_00000001408AD030(Owner_1408AD030* pThis, unsigned int nKey, unsigned int nSubKey, Handle_1408AD030* pResult)
{
    [pThis, &nKey, &nSubKey, &pResult]() mutable -> void
    {
    Array_1408AF610* pSlots = &pThis->tSlots;
    Key_1408AD030 tKey = { nKey, nSubKey };
    Slot_1408AD030* pEnd = reinterpret_cast<Slot_1408AD030*>(pSlots->pData + pSlots->nCount);
    // iblis: differs the search is shared with the 24-byte entry table; only the two keys are read
    Slot_1408AD030* pSlot = reinterpret_cast<Slot_1408AD030*>(sub_00000001408AF610(pSlots, reinterpret_cast<const Entry_1408AF610*>(&tKey)));
    if (pSlot != pEnd && !(nKey < pSlot->nKey || (!(pSlot->nKey < nKey) && nSubKey < pSlot->nSubKey)))
    {
        *pResult = pSlot->tHandle;
        return;
    }
    pResult->pObject = nullptr;
    RefCount_1408AD030* pRep = pResult->pRep;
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
