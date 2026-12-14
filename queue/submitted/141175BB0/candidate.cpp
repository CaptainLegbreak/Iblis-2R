struct Unknown_14074CA20
{
    void* p0;                            // 0x00
    void* p8;                            // 0x08 (non-null when there are unknown fields)
};

struct Message_141175BB0
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    unsigned long long nSecond;          // 0x18
    int nFirst;                          // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with an optional 32-bit varint (field 1) and an optional 64-bit varint (field 2),
// then any unknown fields.
// 0x0000000141175BB0
void sub_0000000141175BB0(Message_141175BB0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        const unsigned long long nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
