extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08

    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Item_141335150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_141335150
{
    const void* pVTable;            // 0x00
    ProtoString_14132B2C0 unknown;  // 0x08, unknown fields
    long long nCapacity;            // 0x18
    char aInline[16];               // 0x20
    unsigned int aHasBits[1];       // 0x30
    int nCachedSize;                // 0x34
    ProtoString_14132B2C0* pName;   // 0x38
    Item_141335150** ppItems;       // 0x40
    int nItems;                     // 0x48
};

// The message's Clear(): empties the string field, clears every repeated item, then the has-bits and unknown fields.
// 0x0000000141335150
void sub_0000000141335150(Message_141335150* pThis)
{
    if (pThis->aHasBits[0] & 1)
    {
        if (pThis->pName != g_0000000141CFBD30)
            pThis->pName->clear();
    }
    for (int i = 0; i < pThis->nItems; ++i)
        pThis->ppItems[i]->Clear();
    pThis->nItems = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
