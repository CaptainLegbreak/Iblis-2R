struct Node_14118F460
{
    void* p0;
    void* p8;
};

struct Metadata_14118F460
{
    Node_14118F460* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_14118F460
{
    void* pVtbl;                            // 0x00
    Metadata_14118F460 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
};

inline unsigned int VarintSize32_14118F460(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    if (nValue < 0x10000000)
        return 4;
    return 5;
}

// Serialized size of a message of five optional bools, cached, plus the varint length prefix.
// 0x000000014118F460
int sub_000000014118F460(Message_14118F460* pThis)
{
    unsigned int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal += 2;
        if ((pThis->nHasBits >> 1) & 1)
            nTotal += 2;
        if ((pThis->nHasBits >> 2) & 1)
            nTotal += 2;
        if ((pThis->nHasBits >> 3) & 1)
            nTotal += 2;
        if ((pThis->nHasBits >> 4) & 1)
            nTotal += 2;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return VarintSize32_14118F460(nTotal) + nTotal;
}
