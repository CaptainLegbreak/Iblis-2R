extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct IMessage_0000000141431510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};

struct RepeatedPtr_0000000141431510
{
    IMessage_0000000141431510** ppItems;           // 0x00
    int nSize;                              // 0x08

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppItems[i]->Clear();
        nSize = 0;
    }
};

struct Message_0000000141431510
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    RepeatedPtr_0000000141431510 tItems;    // 0x48
    char pad58[0x60 - 0x58];
    int n60;                                // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the two strings when set, the int field, every repeated item, the presence bits and the unknown fields.
// 0x0000000141431510
void Message_0000000141431510::Clear()
{
    if (aHasBits[0] & 7)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
