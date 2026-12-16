extern "C" void* memset(void*, int, unsigned long long);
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

struct Message_1413E97B0
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    long long nCapacity;                // 0x18
    char aInline[16];                   // 0x20
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650* pFirst;      // 0x38
    ProtoString_1413B9650* pSecond;     // 0x40
    ProtoString_1413B9650** ppValues;   // 0x48
    int nValues;                        // 0x50
    int nAllocated;                     // 0x54
    int nTotal;                         // 0x58
    int nPad5C;                         // 0x5C
    int nValue;                         // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
};

// The message's Clear(): empties its two string fields when set and its number, every repeated string, then the
// has-bits and unknown fields.
// 0x00000001413E97B0
void sub_00000001413E97B0(Message_1413E97B0* pThis)
{
    if (pThis->aHasBits[0] & 11)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;   // non-original: the empty string read once
        if (pThis->HasBit(0))
        {
            if (pThis->pFirst != pEmpty)
                pThis->pFirst->clear();
        }
        if (pThis->HasBit(1))
        {
            if (pThis->pSecond != pEmpty)
                pThis->pSecond->clear();
        }
        pThis->nValue = 0;
    }
    for (int i = 0; i < pThis->nValues; ++i)
        pThis->ppValues[i]->clear();
    pThis->nValues = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
