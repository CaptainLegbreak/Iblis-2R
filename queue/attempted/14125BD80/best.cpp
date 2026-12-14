struct Sub_14125BD80;

struct Unknown_14125BD80
{
    void* p00;          // 0x00
    void* pFields;      // 0x08
};

struct Metadata_14125BD80
{
    Unknown_14125BD80* pUnknown;   // 0x00
};

struct Msg_14125BD80
{
    const void* pVtbl;              // 0x00
    Metadata_14125BD80 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    Sub_14125BD80* pFirst;          // 0x18
    Sub_14125BD80* pSecond;         // 0x20
};

extern Msg_14125BD80* g_0000000141E10188;   // 0x0000000141E10188
int sub_000000014118E530(Sub_14125BD80* pMessage);   // 0x000000014118E530
int sub_0000000140A6CFB0(Metadata_14125BD80* pMetadata);   // 0x0000000140A6CFB0

// Computes the serialized size of the message and caches it.
// 0x000000014125BD80
int sub_000000014125BD80(Msg_14125BD80* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->aHasBits[0];
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            Sub_14125BD80* pFirst = pThis->pFirst ? pThis->pFirst : g_0000000141E10188->pFirst;
            nTotal += 1 + sub_000000014118E530(pFirst);
        }
        if (pThis->aHasBits[0] & 2)
        {
            Sub_14125BD80* pSecond = pThis->pSecond ? pThis->pSecond : g_0000000141E10188->pSecond;
            nTotal += 1 + sub_000000014118E530(pSecond);
        }
    }
    if (pThis->tMetadata.pUnknown && pThis->tMetadata.pUnknown->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->tMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
