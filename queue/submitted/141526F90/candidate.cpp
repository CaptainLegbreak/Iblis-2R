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

// A sub-message of scalar fields only.
struct Inner_141526F90
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    char pad18[0x18];                   // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    char aScalars[0x10];                // 0x38

    __forceinline void Clear()
    {
        memset(aScalars, 0, sizeof(aScalars));
        memset(aHasBits, 0, sizeof(aHasBits));
        unknown.clear();
    }
};

struct Message_141526F90
{
    const void* pVTable;                // 0x00
    ProtoString_1413B9650 unknown;      // 0x08, unknown fields
    char pad18[0x18];                   // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650* apStrings[3];  // 0x38
    char aScalars[0x20];                // 0x50
    char aMore[8];                      // 0x70
    Inner_141526F90* pFirst;            // 0x78
    Inner_141526F90* pSecond;           // 0x80

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
};

// The message's Clear(): its three strings and scalar fields under their has-bits, two sub-messages when set,
// then the has-bits and unknown fields.
// 0x0000000141526F90
void sub_0000000141526F90(Message_141526F90* pThis)
{
    if (pThis->aHasBits[0] & 0xffu)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;   // non-original: the empty string read once
        memset(pThis->aScalars, 0, sizeof(pThis->aScalars));
        if (pThis->HasBit(0))
        {
            if (pThis->apStrings[0] != pEmpty)
                pThis->apStrings[0]->clear();
        }
        if (pThis->HasBit(1))
        {
            if (pThis->apStrings[1] != pEmpty)
                pThis->apStrings[1]->clear();
        }
        if (pThis->HasBit(2))
        {
            if (pThis->apStrings[2] != pEmpty)
                pThis->apStrings[2]->clear();
        }
    }
    if (pThis->aHasBits[0] & 0xf00u)
    {
        memset(pThis->aMore, 0, sizeof(pThis->aMore));
        if (pThis->HasBit(10) && pThis->pFirst != nullptr)
            pThis->pFirst->Clear();
        if (pThis->HasBit(11) && pThis->pSecond != nullptr)
            pThis->pSecond->Clear();
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
