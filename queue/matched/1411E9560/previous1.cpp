struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Sub1_1411E9560;
struct Sub2_1411E9560;

struct Message_1411E92B0
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub1_1411E9560* pFirst;                 // 0x18
    Sub2_1411E9560* pSecond;                // 0x20
};

extern Message_1411E92B0* g_0000000141E0FD28;   // 0x0000000141E0FD28
int sub_000000014118E1C0(Sub1_1411E9560* pMessage);   // 0x000000014118E1C0
int sub_00000001411ADC60(Sub2_1411E9560* pMessage);   // 0x00000001411ADC60
int UnknownFieldsSize(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// Computes the serialized size (both optional sub-messages, then unknown fields) and caches it at +0x14.
// 0x00000001411E9560
int sub_00000001411E9560(Message_1411E92B0* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nBits))
    {
        Message_1411E92B0* pDefault = g_0000000141E0FD28;
        if (nBits & 1)
            nSize = sub_000000014118E1C0(pThis->pFirst ? pThis->pFirst : pDefault->pFirst) + 1;
        bool bSecond = (pThis->nHasBits >> 1) & 1;
        if (bSecond)
            nSize += 1 + sub_00000001411ADC60(pThis->pSecond ? pThis->pSecond : pDefault->pSecond);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += UnknownFieldsSize(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
