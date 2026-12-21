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

struct IMessage_14142D860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18
};

struct RepeatedPtr_14142D860
{
    IMessage_14142D860** ppItems;           // 0x00
    int nSize;                              // 0x08

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppItems[i]->Clear();
        nSize = 0;
    }
};

struct Message_14142D860
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long aValues38[3];        // 0x38
    ProtoString_1413B9650* pName;           // 0x50
    RepeatedPtr_14142D860 tItems;           // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the scalar fields and the string when set, every repeated item, the presence bits and the
// unknown fields.
// 0x000000014142D860
void Message_14142D860::Clear()
{
    if (aHasBits[0] & 0x7F)
    {
        memset(aValues38, 0, sizeof(aValues38));
        if (HasBit(6) && pName != g_0000000141DEAF58)
            pName->Clear();
    }
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
