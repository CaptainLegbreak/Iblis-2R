// Message size with one fixed32 field (tag and four bytes when set) plus the unknown fields; caches the size and
// returns it with the length varint added, as a length-delimited field would need.
struct sub_000000014122C650Node
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Inner
{
    sub_000000014122C650Node* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_14118E530
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
};

inline unsigned int VarintSize32_14118E530(unsigned int nValue)
{
    if (nValue < (1u << 7))
        return 1;
    if (nValue < (1u << 14))
        return 2;
    if (nValue < (1u << 21))
        return 3;
    if (nValue < (1u << 28))
        return 4;
    return 5;
}

// 0x000000014118E530
unsigned int sub_000000014118E530(Message_14118E530* pMessage)
{
    int nTotal = 0;
    if (pMessage->nHasBits & 0xFF)
    {
        if (pMessage->nHasBits & 1)
            nTotal += 5;
    }
    if (pMessage->tInner.pNode && pMessage->tInner.pNode->p8)
        nTotal += pMessage->tInner.Size();
    pMessage->nCachedSize = nTotal;
    return nTotal + VarintSize32_14118E530(nTotal);
}
