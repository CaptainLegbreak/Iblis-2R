// Computes a protobuf message's size (two optional uint32 fields, then unknown fields), caches it,
// and returns it with its length prefix.
struct Node_1411AC8A0
{
    void* p0;
    void* p8;
};

struct Metadata_1411AC8A0
{
    Node_1411AC8A0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_1411AC8A0
{
    void* pVtbl;                            // 0x00
    Metadata_1411AC8A0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
};

static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

// 0x00000001411AC8A0
int sub_00000001411AC8A0(Message_1411AC8A0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal = VarintSize(pThis->nFirst) + 1;
        if ((pThis->nHasBits >> 1) & 1)
            nTotal += VarintSize(pThis->nSecond) + 1;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return VarintSize(nTotal) + nTotal;
}
