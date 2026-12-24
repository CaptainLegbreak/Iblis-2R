void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00

struct Unknown_1406DCD20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00

inline void WriteUInt64_0000000141148F00(int nField, unsigned long long nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1F00(pOutput, nValue);
}

inline void WriteUInt32_0000000141148F00(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
}

struct Message_0000000141148F00
{
    void* pVtbl;                            // 0x00
    Unknown_1406DCD20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField2;             // 0x18
    unsigned long long nField3;             // 0x20
    unsigned int nField1;                   // 0x28
};

// SerializeWithCachedSizes: field 1 as a 32-bit varint and fields 2 and 3 as 64-bit varints when present, then the
// unknown fields.
// 0x0000000141148F00
void sub_0000000141148F00(Message_0000000141148F00* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteUInt32_0000000141148F00(1, pThis->nField1, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        WriteUInt64_0000000141148F00(2, pThis->nField2, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        WriteUInt64_0000000141148F00(3, pThis->nField3, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
