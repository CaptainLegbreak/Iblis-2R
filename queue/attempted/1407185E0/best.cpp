// Computes the message's size (5 bytes for the fixed-width field 1 when present, plus any unknown fields), caches
// it at 0x14 and returns it together with the size of its varint length prefix.
struct sub_000000014122C650Node
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Inner
{
    sub_000000014122C650Node* pNode;
    unsigned int Size();   // 0x0000000140A6CFB0
};

struct Strc_1407185E0
{
    void* p0;
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nFlags;                    // 0x10
    unsigned int nCachedSize;               // 0x14
};

static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

// 0x00000001407185E0
unsigned int sub_00000001407185E0(Strc_1407185E0* pThis)
{
    unsigned int nSize = (pThis->nFlags & 1) ? 5 : 0;
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        nSize = pThis->tInner.Size() + nSize;
    pThis->nCachedSize = nSize;
    if (nSize < 0x80) return nSize + 1;
    return nSize + VarintSize(nSize);
}
