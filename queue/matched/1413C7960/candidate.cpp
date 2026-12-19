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

struct LiteUnknown_1413C7960
{
    ProtoString_1413B9650 tText;    // 0x00
    char unk0x10[0x18];
};

struct Inner_1413C7960
{
    void* pVtbl;
    LiteUnknown_1413C7960 tUnknown;     // 0x08
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    unsigned long long aValues[4];      // 0x38

    void Clear()
    {
        memset(aValues, 0, sizeof(aValues));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.tText.Clear();
    }
};

struct Message_1413C7960
{
    void* pVtbl;
    LiteUnknown_1413C7960 tUnknown;     // 0x08
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650* pFirst;      // 0x38
    unsigned long long nValue40;        // 0x40
    ProtoString_1413B9650* pSecond;     // 0x48
    unsigned long long nValue50;        // 0x50
    Inner_1413C7960* pInner;            // 0x58
    int nValue60;                       // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001413C7960
void Message_1413C7960::Clear()
{
    if (aHasBits[0] & 255)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        memset(&nValue40, 0, sizeof(nValue40));
        memset(&nValue50, 0, sizeof(nValue50));
        if (HasBit(0) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(4) && pSecond != pEmpty)
            pSecond->Clear();
        if (HasBit(5) && pInner != 0)
            pInner->Clear();
        nValue60 = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.tText.Clear();
}
