struct Sub_1411A21B0;
struct UnknownFields_1411A21B0
{
    void* pUnk00;
    void* pFields;   // 0x08
};
struct Message_1411A21B0
{
    void* pVtbl;
    UnknownFields_1411A21B0* pMetadata;   // 0x08
    unsigned int nHasBits;           // 0x10
    int nCachedSize;                 // 0x14
    Sub_1411A21B0* pSub;                       // 0x18
};
extern Message_1411A21B0* g_0000000141E0FA30;   // 0x0000000141E0FA30
int sub_00000001411AD2E0(Sub_1411A21B0* pSub);   // 0x00000001411AD2E0
int sub_0000000140A6CFB0(UnknownFields_1411A21B0** ppMetadata);   // 0x0000000140A6CFB0

// Computes and caches the message's encoded size.
// 0x00000001411A21B0
int sub_00000001411A21B0(Message_1411A21B0* pThis)
{
    int nTotal = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
            nTotal = sub_00000001411AD2E0(pThis->pSub ? pThis->pSub : g_0000000141E0FA30->pSub) + 1;
    }
    if (pThis->pMetadata && pThis->pMetadata->pFields)
        nTotal += sub_0000000140A6CFB0(&pThis->pMetadata);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
