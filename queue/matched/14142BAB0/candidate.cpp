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

struct Message_14142BAB0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* apStrings[7];    // 0x38
    int nField8;                            // 0x70

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): each of the seven strings that is set and not the shared empty string, the number, then the presence bits and the
// unknown fields.
// 0x000000014142BAB0
void Message_14142BAB0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && apStrings[0] != pEmpty)
            apStrings[0]->Clear();
        if (HasBit(1) && apStrings[1] != pEmpty)
            apStrings[1]->Clear();
        if (HasBit(2) && apStrings[2] != pEmpty)
            apStrings[2]->Clear();
        if (HasBit(3) && apStrings[3] != pEmpty)
            apStrings[3]->Clear();
        if (HasBit(4) && apStrings[4] != pEmpty)
            apStrings[4]->Clear();
        nField8 = 0;
        if (HasBit(6) && apStrings[5] != pEmpty)
            apStrings[5]->Clear();
        if (HasBit(7) && apStrings[6] != pEmpty)
            apStrings[6]->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
