struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Sub1_1411E5D00;
struct Sub2_1411E5D00;


struct RepeatedPtr_141266420
{
    void** ppElements;                      // 0x00
    int nCurrentSize;                       // 0x08
    int nAllocatedSize;                     // 0x0C
    int nTotalSize;                         // 0x10

    int size() const { return nCurrentSize; }
    void* Get(int nIndex) const { return static_cast<void*>(ppElements[nIndex]); }
};

struct Message_141266340
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub1_1411E5D00* pFirst;                 // 0x18
    Sub2_1411E5D00* pSecond;                // 0x20
    RepeatedPtr_141266420 tItems;                 // 0x28
};

extern Message_141266340* g_0000000141E10200;   // 0x0000000141E10200
int sub_000000014118E1C0(Sub1_1411E5D00* pMessage);   // 0x000000014118E1C0
int sub_00000001411ADC60(Sub2_1411E5D00* pMessage);   // 0x00000001411ADC60
int sub_00000001411F81E0(void* pMessage);   // 0x00000001411F81E0
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// Computes the serialized size (two optional sub-messages, the repeated sub-messages, then unknown fields) and
// caches it at +0x14.
// 0x0000000141266420
int sub_0000000141266420(Message_141266340* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nBits))
    {
        Message_141266340* pDefault = g_0000000141E10200;
        if (nBits & 1)
            nSize = sub_000000014118E1C0(pThis->pFirst ? pThis->pFirst : pDefault->pFirst) + 1;
        bool bSecond = (pThis->nHasBits >> 1) & 1;
        if (bSecond)
            nSize += 1 + sub_00000001411ADC60(pThis->pSecond ? pThis->pSecond : pDefault->pSecond);
    }
    nSize += 1 * pThis->tItems.size();
    for (int i = 0; i < pThis->tItems.size(); ++i)
        nSize += sub_00000001411F81E0(pThis->tItems.Get(i));
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
