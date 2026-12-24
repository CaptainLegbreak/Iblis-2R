struct Unknown_1406DCD20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};

struct Message_14114E780
{
    void* pVtbl;                         // 0x00
    Unknown_1406DCD20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    bool bValue;                         // 0x18
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void Forward(Unknown_1406DCD20** ppUnknown, void* pOutput);   // 0x00000001409F2E00

// Serializes a message with one optional bool (field 1), then any unknown fields.
// 0x000000014114E780
void sub_000000014114E780(Message_14114E780* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
    {
        const bool bValue = pThis->bValue;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, bValue ? 1 : 0);   // WriteBool: the varint is 1 or 0
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
