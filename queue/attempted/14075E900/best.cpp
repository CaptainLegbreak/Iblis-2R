struct Unknown_14074CA20
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08 (non-null when there are unknown fields)
};
int sub_0000000140A6CFB0(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Message_14075E900
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
};

// ByteSize: two bytes for each of the thirteen bool fields that is present, plus the unknown fields.
// 0x000000014075E900
int sub_000000014075E900(Message_14075E900* pThis)
{
    int nTotal = 0;
    unsigned int nBits = pThis->nHasBits;
    if (nBits & 0xFF)
    {
        for (int i = 0; i < 8; ++i)
            if ((nBits >> i) & 1)
                nTotal += 2;
    }
    if (nBits & 0xFF00)
    {
        for (int i = 8; i < 13; ++i)
            if ((nBits >> i) & 1)
                nTotal += 2;
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nTotal += sub_0000000140A6CFB0(&pThis->pUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
