struct Unknown_14074CA20
{
    char prefix[8];
    unsigned long long count;
};

int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0

struct String_1411C4C20
{
    char pad00[8];
    unsigned int nSize;                 // 0x08
};

struct Value_1411C4C20
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    int nCachedSize;                    // 0x14
    union
    {
        String_1411C4C20* pString;      // 0x18
        unsigned long long nValue;      // 0x18
    };
    int nKind;                          // 0x20
};

inline unsigned int VarintSize32_1411C4C20(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

// Size of a one-of value message (kinds 1-6) plus its unknown fields; cached, and returned with its length prefix.
// 0x00000001411C4C20
unsigned int sub_00000001411C4C20(Value_1411C4C20* pValue)
{
    unsigned int nTotal = 0;
    switch (pValue->nKind)
    {
    case 1:
    case 2:
        nTotal = 2;
        break;
    case 3:
    case 4:
        nTotal = 9;
        break;
    case 5:
    {
        unsigned int nSize = pValue->pString->nSize;
        nTotal = nSize + 1 + VarintSize32_1411C4C20(nSize);
        break;
    }
    case 6:
        nTotal = 1 + VarintSize64(pValue->nValue);
        break;
    }
    if (pValue->pUnknown && pValue->pUnknown->count)
        nTotal += Size(&pValue->pUnknown);
    pValue->nCachedSize = nTotal;
    return VarintSize32_1411C4C20(nTotal) + nTotal;
}
