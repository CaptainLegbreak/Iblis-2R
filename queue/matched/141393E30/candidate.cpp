// Clears the message: its scalars and strings when set, its two repeated fields, its presence bits and its unknown fields.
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

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_141393E30
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Message_141393E30
{
    void* pVtbl;                            // 0x00
    LiteString_141393E30 tUnknownFields;    // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    long long nValue38;                     // 0x38
    ProtoString_14132B2C0* pFirst;          // 0x40
    ProtoString_14132B2C0* pSecond;         // 0x48
    List_1406B48B0 tFirstList;              // 0x50
    List_1406B48B0 tSecondList;             // 0x68
    bool bValue80;                          // 0x80

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141393E30
void Message_141393E30::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        memset(&nValue38, 0, sizeof(nValue38));
        if (HasBit(2))
        {
            if (pFirst != pEmpty)
                pFirst->Clear();
        }
        bValue80 = false;
        if (HasBit(4))
        {
            if (pSecond != pEmpty)
                pSecond->Clear();
        }
    }
    sub_00000001406B48B0(&tFirstList);
    sub_00000001406B48B0(&tSecondList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknownFields.Clear();
}
