struct Sub_141184200;
struct UnknownFields_141184200
{
    void* pUnk00;
    void* pFields;   // 0x08
};
struct Message_141184200
{
    void* pVtbl;
    UnknownFields_141184200* pMetadata;   // 0x08
    unsigned int nHasBits;           // 0x10
    int nCachedSize;                 // 0x14
    Sub_141184200* pSub;                       // 0x18
};
extern Message_141184200* g_0000000141E0F8B0;   // 0x0000000141E0F8B0
int sub_00000001411906D0(Sub_141184200* pSub);   // 0x00000001411906D0
int sub_0000000140A6CFB0(UnknownFields_141184200** ppMetadata);   // 0x0000000140A6CFB0

// Computes and caches the message's encoded size.
// 0x0000000141184200
int sub_0000000141184200(Message_141184200* pThis)
{
    int nTotal = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
            nTotal = sub_00000001411906D0(pThis->pSub ? pThis->pSub : g_0000000141E0F8B0->pSub) + 1;
    }
    if (pThis->pMetadata && pThis->pMetadata->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->pMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
