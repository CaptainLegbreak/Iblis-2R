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

struct Child_1413CE280
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    int nValue;                             // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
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
            nValue = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1413CE280
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    Child_1413CE280* pChild;                // 0x38

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear(): the child message when present, then the presence bits and unknown fields.
// 0x00000001413CE280
void Message_1413CE280::Clear()
{
    if (HasBit(0) && pChild)
        pChild->Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
