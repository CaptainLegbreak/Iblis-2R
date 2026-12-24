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

struct Child_14133FAB0
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    ProtoString_14132B2C0* pThird;          // 0x48
    int nValue;                             // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xF)
        {
            ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
            if (HasBit(0) && pFirst != pEmpty)
                pFirst->Clear();
            if (HasBit(1) && pSecond != pEmpty)
                pSecond->Clear();
            if (HasBit(2) && pThird != pEmpty)
                pThird->Clear();
            nValue = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14133FAB0
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    Child_14133FAB0* pChild;                // 0x38

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the child message when present, then the presence bits and unknown fields.
// 0x000000014133FAB0
void Message_14133FAB0::Clear()
{
    if (HasBit(0) && pChild)
        pChild->Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
