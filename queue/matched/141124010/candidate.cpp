// 0x0000000141124010  serializes a message with two optional bools (fields 1 and 2), then any unknown fields.

struct Unknown_1406DCD20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};

struct Message_141124010
{
    void* pVtbl;                        // 0x00
    Unknown_1406DCD20* pUnknown;        // 0x08
    unsigned int nHasBits;              // 0x10
    char unk0x14[0x04];
    bool bFirst;                        // 0x18
    bool bSecond;                       // 0x19

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00

// 0x0000000141124010
void sub_0000000141124010(Message_141124010* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const bool bValue = pThis->bFirst;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, bValue ? 1 : 0);
    }
    if (pThis->HasBit(1))
    {
        const bool bValue = pThis->bSecond;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1D20(pOutput, bValue ? 1 : 0);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
