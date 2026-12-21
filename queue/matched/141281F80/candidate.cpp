void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

inline void WriteUInt32_0000000141281F80(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_0000000141281F80
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nField1;                   // 0x18
    unsigned int nField2;                   // 0x1C
    unsigned int nField3;                   // 0x20
};

// SerializeWithCachedSizes: three optional 32-bit varint fields (1 to 3), then the unknown fields.
// 0x0000000141281F80
void sub_0000000141281F80(Message_0000000141281F80* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteUInt32_0000000141281F80(1, pThis->nField1, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        WriteUInt32_0000000141281F80(2, pThis->nField2, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        WriteUInt32_0000000141281F80(3, pThis->nField3, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
