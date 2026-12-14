struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Message_14126AF90
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int nFirst;                             // 0x18
    int nSecond;                            // 0x1C
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void Forward(Unknown_14074CA20** ppUnknown, void* pOutput);   // 0x0000000140A6CB10

// Serializes a message with two optional varints (fields 1 and 2), then any unknown fields.
// 0x000000014126AF90
void sub_000000014126AF90(Message_14126AF90* pThis, void* pOutput)
{
    if (static_cast<unsigned char>(pThis->nHasBits) & 1)
    {
        const int nValue = pThis->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    bool bSecond = (pThis->nHasBits >> 1) & 1;
    if (bSecond)
    {
        const int nValue = pThis->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        Forward(&pThis->pUnknown, pOutput);
}
