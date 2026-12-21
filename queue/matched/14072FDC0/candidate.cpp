struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct Message_14072FDC0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    unsigned long long nField1;             // 0x18
    unsigned long long nField2;             // 0x20
    bool bField3;                           // 0x28
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with two optional 64-bit varints (fields 1 and 2) and an optional bool (field 3),
// then any unknown fields.
// 0x000000014072FDC0
void sub_000000014072FDC0(Message_14072FDC0* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        const unsigned long long nValue = pThis->nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        const unsigned long long nValue = pThis->nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
    {
        const bool bValue = pThis->bField3;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
