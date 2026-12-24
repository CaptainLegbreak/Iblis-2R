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

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

// The unknown fields, kept as a string.
struct UnknownString_14132A3C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char* pBuffer;              // 0x18
};

// RepeatedPtrField<string>.
struct RepeatedString_14132A3C0
{
    ProtoString_14132B2C0** ppElements;   // 0x00
    int nCurrentSize;                     // 0x08
    int nAllocatedSize;                   // 0x0C
    int nTotalSize;                       // 0x10

    void Clear()
    {
        for (int i = 0; i < nCurrentSize; i++)
            ppElements[i]->Clear();
        nCurrentSize = 0;
    }
};

inline bool HasBit_14132A3C0(const unsigned int* pBits, int nBit) { return (pBits[nBit / 32] >> (nBit % 32)) & 1; }

struct Message_14132A3C0
{
    const void* pVtbl;                    // 0x00
    UnknownString_14132A3C0 tUnknown;     // 0x08
    char pad28[0x30 - 0x28];
    unsigned int aHasBits[1];             // 0x30
    int nCachedSize;                      // 0x34
    ProtoString_14132B2C0* p38;           // 0x38
    ProtoString_14132B2C0* p40;           // 0x40
    ProtoString_14132B2C0* p48;           // 0x48
    long long n50;                        // 0x50
    ProtoString_14132B2C0* p58;           // 0x58
    RepeatedString_14132A3C0 t60;         // 0x60
    RepeatedString_14132A3C0 t78;         // 0x78

    void sub_000000014132A3C0();
};

// Clear(): empties the present string fields, zeroes the integer, clears both repeated string fields, the presence
// bits and the unknown fields.
// 0x000000014132A3C0
void Message_14132A3C0::sub_000000014132A3C0()
{
    if (aHasBits[0] & 0x1F)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (HasBit_14132A3C0(aHasBits, 0))
        {
            if (p38 != pEmpty)
                p38->Clear();
        }
        if (HasBit_14132A3C0(aHasBits, 1))
        {
            if (p40 != pEmpty)
                p40->Clear();
        }
        if (HasBit_14132A3C0(aHasBits, 2))
        {
            if (p48 != pEmpty)
                p48->Clear();
        }
        bool bHas58 = HasBit_14132A3C0(aHasBits, 4);
        n50 = 0;
        if (bHas58)
        {
            if (p58 != pEmpty)
                p58->Clear();
        }
    }
    t60.Clear();
    t78.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.pData[0] = 0;
    tUnknown.nSize = 0;
}
