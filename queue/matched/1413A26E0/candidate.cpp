extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct IMessage_00000001413A26E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};

struct RepeatedPtr_00000001413A26E0
{
    IMessage_00000001413A26E0** ppItems;           // 0x00
    int nSize;                              // 0x08

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppItems[i]->Clear();
        nSize = 0;
    }
};

struct Message_00000001413A26E0
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    RepeatedPtr_00000001413A26E0 tItems;    // 0x48
    char pad58[0x60 - 0x58];
    int n60;                                // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the two strings when set, the int field, every repeated item, the presence bits and the unknown fields.
// 0x00000001413A26E0
void Message_00000001413A26E0::Clear()
{
    if (aHasBits[0] & 7)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (HasBit(0) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(1) && pSecond != pEmpty)
            pSecond->Clear();
        n60 = 0;
    }
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
