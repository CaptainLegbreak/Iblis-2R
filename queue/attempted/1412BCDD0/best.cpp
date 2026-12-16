struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Sub1_1412BCDD0;
struct Sub2_1412BCDD0;

struct Deletable_00000001412B9850
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub1_1412BCDD0* pFirst;                 // 0x18
    Sub2_1412BCDD0* pSecond;                // 0x20
};

extern Deletable_00000001412B9850* g_0000000141E10528;   // 0x0000000141E10528
int sub_00000001411AD2E0(Sub1_1412BCDD0* pMessage);   // 0x00000001411AD2E0
int sub_00000001411ADC60(Sub2_1412BCDD0* pMessage);   // 0x00000001411ADC60
int UnknownFieldsSize(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// Computes the serialized size (both optional sub-messages, then unknown fields) and caches it at +0x14.
// 0x00000001412BCDD0
int sub_00000001412BCDD0(Deletable_00000001412B9850* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nBits))
    {
        Deletable_00000001412B9850* pDefault = g_0000000141E10528;
        if (nBits & 1)
            nSize = sub_00000001411AD2E0(pThis->pFirst ? pThis->pFirst : pDefault->pFirst) + 1;
        bool bSecond = (pThis->nHasBits >> 1) & 1;
        if (bSecond)
            nSize += 1 + sub_00000001411ADC60(pThis->pSecond ? pThis->pSecond : pDefault->pSecond);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
