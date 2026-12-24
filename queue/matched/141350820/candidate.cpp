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

struct Item_141350820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemField_141350820
{
    Item_141350820** ppElements;        // 0x00
    int nCount;                         // 0x08
    int nAllocated;                     // 0x0C
    void* pRep;                         // 0x10
    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
            ppElements[i]->Clear();
        nCount = 0;
    }
};

struct StringField_141350820
{
    ProtoString_14132B2C0** ppElements; // 0x00
    int nCount;                         // 0x08
    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
        {
            ProtoString_14132B2C0* pValue = ppElements[i];
            pValue->pData[0] = 0;
            pValue->nSize = 0;
        }
        nCount = 0;
    }
};

struct Message_141350820
{
    const void* pVTable;                // 0x00
    ProtoString_14132B2C0 unknown;      // 0x08, unknown fields
    long long nCapacity;                // 0x18
    char aInline[16];                   // 0x20
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ItemField_141350820 items;          // 0x38
    StringField_141350820 names;        // 0x50
};

// The message's Clear(): clears every repeated item, empties every repeated string, then the has-bits and unknown fields.
// 0x0000000141350820
void sub_0000000141350820(Message_141350820* pThis)
{
    pThis->items.Clear();
    pThis->names.Clear();
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
