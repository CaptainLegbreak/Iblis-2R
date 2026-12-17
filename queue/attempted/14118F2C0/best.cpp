struct Node_14118F2C0
{
    void* p0;
    void* p8;
};

struct Metadata_14118F2C0
{
    Node_14118F2C0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_14118F2C0
{
    void* pVtbl;                            // 0x00
    Metadata_14118F2C0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    double fFirst;                          // 0x18
    double fSecond;                         // 0x20
};

inline int VarintSize32_14118F2C0(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    if (nValue < (1 << 14))
        return 2;
    if (nValue < (1 << 21))
        return 3;
    if (nValue < (1 << 28))
        return 4;
    return 5;
}

// Computes the serialized size of the message with two optional 8-byte fields, caches it, and returns it with its length prefix.
// 0x000000014118F2C0
int sub_000000014118F2C0(Message_14118F2C0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal = 9;
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            nTotal += 9;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return VarintSize32_14118F2C0(nTotal) + nTotal;
}
