struct Unknown_1406DCD20
{
    void* p0;                            // 0x00
    void* p8;                            // 0x08 (non-null when there are unknown fields)
};

struct Message_1410F1700
{
    void* pVtbl;                         // 0x00
    Unknown_1406DCD20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    unsigned long long nSecond;          // 0x18
    int nFirst;                          // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00

// Serializes a message with an optional 32-bit varint (field 1) and an optional 64-bit varint (field 2),
// then any unknown fields.
// 0x00000001410F1700
void sub_00000001410F1700(Message_1410F1700* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const int nValue = pThis->nFirst;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasBit(1))
    {
        const unsigned long long nValue = pThis->nSecond;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
