void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

inline void WriteUInt64_00000001411CD6D0(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

inline void WriteUInt32_00000001411CD6D0(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_00000001411CD6D0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nField2;             // 0x18
    unsigned long long nField3;             // 0x20
    unsigned int nField1;                   // 0x28
};

// SerializeWithCachedSizes: field 1 as a 32-bit varint and fields 2 and 3 as 64-bit varints when present, then the
// unknown fields.
// 0x00000001411CD6D0
void sub_00000001411CD6D0(Message_00000001411CD6D0* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteUInt32_00000001411CD6D0(1, pThis->nField1, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        WriteUInt64_00000001411CD6D0(2, pThis->nField2, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        WriteUInt64_00000001411CD6D0(3, pThis->nField3, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
