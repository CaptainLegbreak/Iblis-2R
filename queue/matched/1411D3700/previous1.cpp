// 0x00000001411D3700  serializes a message with an optional 64-bit varint (field 1) and two optional strings
// (fields 2 and 3), then any unknown fields.

struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct String_14074CA20;

struct Message_1411D3700
{
    void* pVtbl;                        // 0x00
    Unknown_14074CA20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    char unk0x14[0x04];
    unsigned long long nFirst;          // 0x18
    const String_14074CA20* pSecond;    // 0x20
    const String_14074CA20* pThird;     // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// 0x00000001411D3700
void sub_00000001411D3700(Message_1411D3700* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const unsigned long long nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pSecond, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7C730(3, pThis->pThird, pOutput);
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
