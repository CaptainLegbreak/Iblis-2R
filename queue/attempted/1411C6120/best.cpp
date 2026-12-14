struct Sub_1411C6120;

struct Unknown_1411C6120
{
    void* p00;          // 0x00
    void* pFields;      // 0x08
};

struct Metadata_1411C6120
{
    Unknown_1411C6120* pUnknown;   // 0x00
};

struct Msg_1411C6120
{
    const void* pVtbl;              // 0x00
    Metadata_1411C6120 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    Sub_1411C6120* pFirst;          // 0x18
    Sub_1411C6120* pSecond;         // 0x20
};

extern Msg_1411C6120* g_0000000141E0FB78;   // 0x0000000141E0FB78
int sub_000000014118F2C0(Sub_1411C6120* pMessage);   // 0x000000014118F2C0
int sub_0000000140A6CFB0(Metadata_1411C6120* pMetadata);   // 0x0000000140A6CFB0

// Computes the serialized size of the message and caches it.
// 0x00000001411C6120
int sub_00000001411C6120(Msg_1411C6120* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->aHasBits[0];
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            Sub_1411C6120* pFirst = pThis->pFirst ? pThis->pFirst : g_0000000141E0FB78->pFirst;
            nTotal += 1 + sub_000000014118F2C0(pFirst);
        }
        if (pThis->aHasBits[0] & 2)
        {
            Sub_1411C6120* pSecond = pThis->pSecond ? pThis->pSecond : g_0000000141E0FB78->pSecond;
            nTotal += 1 + sub_000000014118F2C0(pSecond);
        }
    }
    if (pThis->tMetadata.pUnknown && pThis->tMetadata.pUnknown->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->tMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
