struct Sub_14118D990;

struct Unknown_14118D990
{
    void* p00;          // 0x00
    void* pFields;      // 0x08
};

struct Metadata_14118D990
{
    Unknown_14118D990* pUnknown;   // 0x00
};

struct Msg_14118D990
{
    const void* pVtbl;              // 0x00
    Metadata_14118D990 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    Sub_14118D990* pFirst;          // 0x18
    Sub_14118D990* pSecond;         // 0x20
};

extern Msg_14118D990* g_0000000141E0F8F8;   // 0x0000000141E0F8F8
int sub_0000000141191810(Sub_14118D990* pMessage);   // 0x0000000141191810
int sub_0000000140A6CFB0(Metadata_14118D990* pMetadata);   // 0x0000000140A6CFB0

// Computes the serialized size of the message and caches it.
// 0x000000014118D990
int sub_000000014118D990(Msg_14118D990* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->aHasBits[0];
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            Sub_14118D990* pFirst = pThis->pFirst ? pThis->pFirst : g_0000000141E0F8F8->pFirst;
            nTotal += 1 + sub_0000000141191810(pFirst);
        }
        if (pThis->aHasBits[0] & 2)
        {
            Sub_14118D990* pSecond = pThis->pSecond ? pThis->pSecond : g_0000000141E0F8F8->pSecond;
            nTotal += 1 + sub_0000000141191810(pSecond);
        }
    }
    if (pThis->tMetadata.pUnknown && pThis->tMetadata.pUnknown->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->tMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
