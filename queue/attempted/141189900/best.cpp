void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt32_0000000141189900(int nField, const unsigned int& nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_0000000141189900
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    const String_14074CA20* pName;          // 0x18
    unsigned int* pValues;                  // 0x20
    int nValues;                            // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: field 1 as a string when present, every value of repeated 32-bit varint field 2, then the
// unknown fields.
// 0x0000000141189900
void sub_0000000141189900(Message_0000000141189900* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    for (int i = 0; i < pThis->nValues; i++)
    {
        unsigned int nValue = pThis->pValues[i];
        WriteUInt32_0000000141189900(2, *&nValue, pOutput);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
