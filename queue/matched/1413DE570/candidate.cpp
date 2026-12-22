extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08

    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// The sub-message: four scalar fields, four strings and a second group of scalars.
struct Inner_1413DE570
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    char pad18[0x18];                   // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    char aScalars[0x10];                // 0x38
    ProtoString_1413B9650* apStrings[4];  // 0x48
    char aMore[0x19];                   // 0x68

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    __forceinline void Clear()
    {
        if (aHasBits[0] & 0xffu)
        {
            ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;   // non-original: the empty string read once
            memset(aScalars, 0, sizeof(aScalars));
            if (HasBit(4))
            {
                if (apStrings[0] != pEmpty)
                    apStrings[0]->clear();
            }
            if (HasBit(5))
            {
                if (apStrings[1] != pEmpty)
                    apStrings[1]->clear();
            }
            if (HasBit(6))
            {
                if (apStrings[2] != pEmpty)
                    apStrings[2]->clear();
            }
            if (HasBit(7))
            {
                if (apStrings[3] != pEmpty)
                    apStrings[3]->clear();
            }
        }
        if (aHasBits[0] & 0x1f00u)
            memset(aMore, 0, sizeof(aMore));
        memset(aHasBits, 0, sizeof(aHasBits));
        unknown.clear();
    }
};

struct Message_1413DE570
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    char pad18[0x18];                   // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    Inner_1413DE570* pInner;            // 0x38
};

// The message's Clear(): clears its one sub-message when set, then the has-bits and unknown fields.
// 0x00000001413DE570
void sub_00000001413DE570(Message_1413DE570* pThis)
{
    if ((pThis->aHasBits[0] & 1) && pThis->pInner != nullptr)
        pThis->pInner->Clear();
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
