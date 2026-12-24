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

struct Message_14148A040
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* apStrings[7];    // 0x38, fields 1 to 7

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): each of the seven strings that is set and not the shared empty string, then the presence bits and the
// unknown fields.
// 0x000000014148A040
void Message_14148A040::Clear()
{
    if (aHasBits[0] & 0x7F)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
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
        if (HasBit(5) && apStrings[5] != pEmpty)
            apStrings[5]->Clear();
        if (HasBit(6) && apStrings[6] != pEmpty)
            apStrings[6]->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
