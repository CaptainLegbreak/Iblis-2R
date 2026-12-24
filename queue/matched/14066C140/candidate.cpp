class Value_14066C140
{
public:
    virtual ~Value_14066C140();
};

struct Slot_14066C140
{
    char pad00[0x08];
    Value_14066C140 tValue;                 // 0x08 (storage)
    char pad10[0x48 - 0x10];
    bool bHasValue;                         // 0x48
    char pad49[0x50 - 0x49];
};

struct Array_14066C140
{
    Slot_14066C140* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

// Destroys every held value and empties the array.
// 0x000000014066C140
void sub_000000014066C140(Array_14066C140* pThis)
{
    Slot_14066C140* pEnd = pThis->pData + pThis->nCount;
    for (Slot_14066C140* pSlot = pThis->pData; pSlot != pEnd; ++pSlot)
    {
        if (pSlot->bHasValue)
        {
            pSlot->tValue.~Value_14066C140();
        }
        pSlot->bHasValue = false;
    }
    pThis->nCount = 0;
}
