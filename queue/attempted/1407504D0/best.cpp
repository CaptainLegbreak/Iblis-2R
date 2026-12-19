// Computes the serialized size of a message with five optional fields, caching it.
struct Node_1407504D0
{
    void* p0;
    void* p8;
};

struct Metadata_1407504D0
{
    Node_1407504D0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct String_1407504D0
{
    void* p0;
    unsigned int nLength;
};

struct Message_1407504D0
{
    void* pVtbl;                            // 0x00
    Metadata_1407504D0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    String_1407504D0* pFirst;               // 0x18
    String_1407504D0* pSecond;              // 0x20
    unsigned long long nThird;              // 0x28
    unsigned int nFourth;                   // 0x30
    unsigned int nFifth;                    // 0x34
};

int sub_0000000140A6BCC0(unsigned long long nValue);   // 0x0000000140A6BCC0

inline int VarintSize32(unsigned int nValue)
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

// 0x00000001407504D0
int sub_00000001407504D0(Message_1407504D0* pThis)
{
    int nTotal = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
            nTotal += 1 + VarintSize32(pThis->pFirst->nLength) + pThis->pFirst->nLength;
        if ((nHasBits >> 1) & 1)
            nTotal += 1 + VarintSize32(pThis->pSecond->nLength) + pThis->pSecond->nLength;
        if ((nHasBits >> 2) & 1)
            nTotal += 1 + sub_0000000140A6BCC0(pThis->nThird);
        if ((nHasBits >> 3) & 1)
            nTotal += 1 + VarintSize32(pThis->nFourth);
        if ((nHasBits >> 4) & 1)
            nTotal += 1 + VarintSize32(pThis->nFifth);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
