class Value_1406DBD70
{
public:
    virtual ~Value_1406DBD70();
};

struct Slot_1406DBD70
{
    char pad00[0x08];
    Value_1406DBD70 tValue;                 // 0x08 (storage)
    char pad10[0x48 - 0x10];
    bool bHasValue;                         // 0x48
    char pad49[0x50 - 0x49];
};

struct Array_1406DBD70
{
    Slot_1406DBD70* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
};

// Destroys every held value and empties the array.
// 0x00000001406DBD70
void sub_00000001406DBD70(Array_1406DBD70* pThis)
{
    Slot_1406DBD70* pEnd = pThis->pData + pThis->nCount;
    for (Slot_1406DBD70* pSlot = pThis->pData; pSlot != pEnd; ++pSlot)
    {
        if (pSlot->bHasValue)
        {
            pSlot->tValue.~Value_1406DBD70();
        }
        pSlot->bHasValue = false;
    }
    pThis->nCount = 0;
}
