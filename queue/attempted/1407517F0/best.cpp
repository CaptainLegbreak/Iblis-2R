// The serialized size of the message with three optional uint32 fields, one optional int32 and three
// optional bools (protoc 2.6 ByteSize), caching it.
struct Node_1407517F0
{
    void* p0;
    void* p8;
};

struct Metadata_1407517F0
{
    Node_1407517F0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_1407517F0
{
    void* pVtbl;                            // 0x00
    Metadata_1407517F0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
    unsigned int nThird;                    // 0x20
    int nFourth;                            // 0x24
    bool bFifth;                            // 0x28
    bool bSixth;                            // 0x29
    bool bSeventh;                          // 0x2A
};

static inline int VarintSize32_1407517F0(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    else if (nValue < (1 << 14))
        return 2;
    else if (nValue < (1 << 21))
        return 3;
    else if (nValue < (1 << 28))
        return 4;
    else
        return 5;
}

static inline int Int32Size_1407517F0(int nValue)
{
    if (nValue < 0)
        return 10;
    return VarintSize32_1407517F0(nValue);
}

// 0x00000001407517F0
int sub_00000001407517F0(Message_1407517F0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if ((unsigned char)pThis->nHasBits & 1)
            nTotal += 1 + VarintSize32_1407517F0(pThis->nFirst);
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            nTotal += 1 + VarintSize32_1407517F0(pThis->nSecond);
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            nTotal += 1 + VarintSize32_1407517F0(pThis->nThird);
        if ((unsigned char)(pThis->nHasBits >> 3) & 1)
            nTotal += 1 + Int32Size_1407517F0(pThis->nFourth);
        if ((unsigned char)(pThis->nHasBits >> 4) & 1)
            nTotal += 1 + 1;
        if ((unsigned char)(pThis->nHasBits >> 5) & 1)
            nTotal += 1 + 1;
        if ((unsigned char)(pThis->nHasBits >> 6) & 1)
            nTotal += 1 + 1;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
