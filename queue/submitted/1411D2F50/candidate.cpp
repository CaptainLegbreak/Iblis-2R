struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08 (non-null when there are unknown fields)
};

struct Message_1411D2F50
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    char unk0x14[0x04];
    bool bValue;                         // 0x18
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with one optional bool (field 1), then any unknown fields.
// 0x00000001411D2F50
void sub_00000001411D2F50(Message_1411D2F50* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
    {
        const bool bValue = pThis->bValue;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);   // WriteBool: the varint is 1 or 0
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
