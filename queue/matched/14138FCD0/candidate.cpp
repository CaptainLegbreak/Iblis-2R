// Clear(): resets the numeric fields and any set string fields, the has-bits, then the unknown-field string.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct InlineString14138FCD0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

inline void ClearString14138FCD0(ProtoString_14132B2C0* pString)
{
    pString->pData[0] = 0;
    pString->nSize = 0;
}

struct Message14141EAF0
{
    const void* pVTable;                    // 0x00
    InlineString14138FCD0 Unknown;          // 0x08
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char aFields[0x20];                     // 0x38
    ProtoString_14132B2C0* pFirst;          // 0x58
    ProtoString_14132B2C0* pSecond;         // 0x60
    ProtoString_14132B2C0* pThird;          // 0x68
    void Clear();
};

// 0x000000014138FCD0
void Message14141EAF0::Clear()
{
    if (nHasBits & 0x7f)
    {
        ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
        memset(aFields, 0, sizeof(aFields));
        bool bFirst = (nHasBits >> 4) & 1;
        if (bFirst && pFirst != pDefault)
            ClearString14138FCD0(pFirst);
        bool bSecond = (nHasBits >> 5) & 1;
        if (bSecond && pSecond != pDefault)
            ClearString14138FCD0(pSecond);
        bool bThird = (nHasBits >> 6) & 1;
        if (bThird && pThird != pDefault)
            ClearString14138FCD0(pThird);
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    Unknown.pData[0] = 0;
    Unknown.nSize = 0;
}
