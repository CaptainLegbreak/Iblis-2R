void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteBool_0000000141180550(int nField, bool bValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
}

struct Message_0000000141180550
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    bool* pFlags;                           // 0x18
    int nFlags;                             // 0x20
    char pad24[4];
    const String_14074CA20* pName;          // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: every value of repeated bool field 1, field 2 as a string when present, then the unknown
// fields.
// 0x0000000141180550
void sub_0000000141180550(Message_0000000141180550* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nFlags; i++)
        WriteBool_0000000141180550(1, pThis->pFlags[i], pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pName, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
