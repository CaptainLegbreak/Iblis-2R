struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct Message_1411936B0
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    int nFirst;                          // 0x18
    int nSecond;                         // 0x1C
    unsigned long long nFourth;          // 0x20
    int nThird;                          // 0x28
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes three 32-bit varints (fields 1 to 3) and one 64-bit varint (field 4), then any unknown fields.
// 0x00000001411936B0
void sub_00000001411936B0(Message_1411936B0* pThis, void* pOutput)
{
    bool bHasFirst = pThis->nHasBits & 1;
    if (bHasFirst)
    {
        const int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (static_cast<unsigned char>(pThis->nHasBits >> 1) & 1)
    {
        const int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (static_cast<unsigned char>(pThis->nHasBits >> 2) & 1)
    {
        const int nValue = pThis->nThird;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (static_cast<unsigned char>(pThis->nHasBits >> 3) & 1)
    {
        const unsigned long long nValue = pThis->nFourth;
        sub_0000000140A6BA30(pOutput, 0x20);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
