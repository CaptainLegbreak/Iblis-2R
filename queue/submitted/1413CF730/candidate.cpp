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

struct Message_1413CF730
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    long long nCapacity;                // 0x18
    char aInline[16];                   // 0x20
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650** ppValues;   // 0x38
    int nValues;                        // 0x40
    int nAllocated;                     // 0x44
    int nTotal;                         // 0x48
    int nPad4C;                         // 0x4C
    ProtoString_1413B9650* pFirst;      // 0x50
    ProtoString_1413B9650* pSecond;     // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
};

// The message's Clear(): empties its two string fields when set, every repeated string, then the has-bits and
// unknown fields.
// 0x00000001413CF730
void sub_00000001413CF730(Message_1413CF730* pThis)
{
    if (pThis->aHasBits[0] & 6)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;   // non-original: the empty string read once
        if (pThis->HasBit(1))
        {
            if (pThis->pFirst != pEmpty)
                pThis->pFirst->clear();
        }
        if (pThis->HasBit(2))
        {
            if (pThis->pSecond != pEmpty)
                pThis->pSecond->clear();
        }
    }
    for (int i = 0; i < pThis->nValues; ++i)
        pThis->ppValues[i]->clear();
    pThis->nValues = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
