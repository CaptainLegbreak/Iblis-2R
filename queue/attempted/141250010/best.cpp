struct Node_141250010
{
    void* p0;
    void* p8;
};

struct Metadata_141250010
{
    Node_141250010* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_141250010
{
    void* pVtbl;                            // 0x00
    Metadata_141250010 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* pField;                           // 0x18
};

extern Message_141250010* g_0000000141E10120;   // 0x0000000141E10120

int sub_000000014124E040(void* pMessage);   // 0x000000014124E040

inline int VarintSize32_141250010(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

// Computes the serialized size of the message with one optional sub-message, caching it.
// 0x0000000141250010
int sub_0000000141250010(Message_141250010* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            void* pMessage = pThis->pField ? pThis->pField : g_0000000141E10120->pField;
            int nSize = sub_000000014124E040(pMessage);
            nTotal = nSize + 1 + VarintSize32_141250010(nSize);
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
