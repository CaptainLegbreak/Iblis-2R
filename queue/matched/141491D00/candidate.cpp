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

// A lite message: its unknown fields are kept as a string.
struct Message_141491D00
{
    void* pVtbl;                                // 0x00
    ProtoString_14132B2C0 tUnknown;             // 0x08
    char pad18[0x18];
    unsigned int nHasBits;                      // 0x30
    int nCachedSize;                            // 0x34
    ProtoString_14132B2C0* pString38;           // 0x38
    ProtoString_14132B2C0* pString40;           // 0x40
    long long n48;                              // 0x48
    ProtoString_14132B2C0* pString50;           // 0x50
    ProtoString_14132B2C0* pString58;           // 0x58
    ProtoString_14132B2C0* pString60;           // 0x60
    ProtoString_14132B2C0* pString68;           // 0x68
    int n70;                                    // 0x70

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// Empties the six string fields that are set (unless they are the shared empty string), zeroes the two scalars,
// clears the has-bits and the unknown fields.
// 0x0000000141491D00
void Message_141491D00::Clear()
{
    if (nHasBits & 0xFF)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (HasBit(0) && pString38 != pEmpty)
            pString38->Clear();
        if (HasBit(1) && pString40 != pEmpty)
            pString40->Clear();
        n48 = 0;
        if (HasBit(3) && pString50 != pEmpty)
            pString50->Clear();
        if (HasBit(4) && pString58 != pEmpty)
            pString58->Clear();
        if (HasBit(5) && pString60 != pEmpty)
            pString60->Clear();
        if (HasBit(6) && pString68 != pEmpty)
            pString68->Clear();
        n70 = 0;
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
