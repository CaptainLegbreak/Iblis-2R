struct Sub_14125B820;

struct Unknown_14125B820
{
    void* p00;          // 0x00
    void* pFields;      // 0x08
};

struct Metadata_14125B820
{
    Unknown_14125B820* pUnknown;   // 0x00
};

struct Msg_14125B820
{
    const void* pVtbl;              // 0x00
    Metadata_14125B820 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    Sub_14125B820* pFirst;          // 0x18
    Sub_14125B820* pSecond;         // 0x20
};

extern Msg_14125B820* g_0000000141E101B8;   // 0x0000000141E101B8
int sub_000000014118E530(Sub_14125B820* pMessage);   // 0x000000014118E530
int sub_0000000140A6CFB0(Metadata_14125B820* pMetadata);   // 0x0000000140A6CFB0

// Computes the serialized size of the message and caches it.
// 0x000000014125B820
int sub_000000014125B820(Msg_14125B820* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->aHasBits[0];
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            Sub_14125B820* pFirst = pThis->pFirst ? pThis->pFirst : g_0000000141E101B8->pFirst;
            nTotal += 1 + sub_000000014118E530(pFirst);
        }
        if (pThis->aHasBits[0] & 2)
        {
            Sub_14125B820* pSecond = pThis->pSecond ? pThis->pSecond : g_0000000141E101B8->pSecond;
            nTotal += 1 + sub_000000014118E530(pSecond);
        }
    }
    if (pThis->tMetadata.pUnknown && pThis->tMetadata.pUnknown->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->tMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
