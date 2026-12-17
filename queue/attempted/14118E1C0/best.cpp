// Gives the serialized size of the message with its length prefix: two optional 32-bit fixed fields and an
// optional varint, plus the unknown fields; the size without the prefix is cached.
struct Node_14118E1C0
{
    void* p0;
    void* p8;
};

struct Metadata_14118E1C0
{
    Node_14118E1C0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_14118E1C0
{
    void* pVtbl;                            // 0x00
    Metadata_14118E1C0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
    unsigned int nThird;                    // 0x20
};

static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

// 0x000000014118E1C0
int sub_000000014118E1C0(void* pMessage)
// iblis: differs the callers pass any message
{
    Message_14118E1C0* pThis = (Message_14118E1C0*)pMessage;
    unsigned int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal += 5;
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            nTotal += 5;
        if ((unsigned char)(pThis->nHasBits >> 2) & 1)
            nTotal += 1 + VarintSize(pThis->nThird);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    if (nTotal < 0x80)
        return nTotal + 1;
    return nTotal + VarintSize(nTotal);
}
