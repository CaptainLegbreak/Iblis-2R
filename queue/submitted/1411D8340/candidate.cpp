struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_1411D8340
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    unsigned long long nFirst;              // 0x18 (field 1)
    String_14074CA20* pThird;               // 0x20 (field 3)
    String_14074CA20* pFourth;              // 0x28 (field 4)
    unsigned int nSecond;                   // 0x30 (field 2)
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes fields 1 (uint64), 2 (uint32), 3 and 4 (strings), then any unknown fields.
// 0x00000001411D8340
void sub_00000001411D8340(Message_1411D8340* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        const unsigned long long nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        const unsigned int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
        sub_0000000140A7C730(3, pThis->pThird, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 3) & 1)
        sub_0000000140A7C730(4, pThis->pFourth, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
