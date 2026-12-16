extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08

    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Item_1413C34E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_1413C34E0
{
    const void* pVTable;            // 0x00
    ProtoString_1413B9650 unknown;  // 0x08, unknown fields
    long long nCapacity;            // 0x18
    char aInline[16];               // 0x20
    unsigned int aHasBits[1];       // 0x30
    int nCachedSize;                // 0x34
    ProtoString_1413B9650* pName;   // 0x38
    Item_1413C34E0** ppItems;       // 0x40
    int nItems;                     // 0x48
};

// The message's Clear(): empties the string field, clears every repeated item, then the has-bits and unknown fields.
// 0x00000001413C34E0
void sub_00000001413C34E0(Message_1413C34E0* pThis)
{
    if (pThis->aHasBits[0] & 1)
    {
        if (pThis->pName != g_0000000141DEAF58)
            pThis->pName->clear();
    }
    for (int i = 0; i < pThis->nItems; ++i)
        pThis->ppItems[i]->Clear();
    pThis->nItems = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
