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

struct RepeatedString_0000000141428380
{
    ProtoString_1413B9650** ppItems;        // 0x00
    int nSize;                              // 0x08

    void Clear()
    {
        for (int i = 0; i < nSize; i++)
            ppItems[i]->Clear();
        nSize = 0;
    }
};

struct Message_0000000141428380
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    RepeatedString_0000000141428380 tNames; // 0x50
    char pad60[0x68 - 0x60];
    int n68;                                // 0x68

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the three strings when set, the int field, every repeated string, the presence bits and the unknown fields.
// 0x0000000141428380
void Message_0000000141428380::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(1) && pSecond != pEmpty)
            pSecond->Clear();
        if (HasBit(2) && pThird != pEmpty)
            pThird->Clear();
        n68 = 0;
    }
    tNames.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
