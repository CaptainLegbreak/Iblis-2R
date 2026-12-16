struct String_14140E190;
int sub_0000000140A6BCC0(String_14140E190* pString);   // 0x0000000140A6BCC0

struct Inner_14140E190
{
    void* pVtable;                  // 0x00
    unsigned int nValue;            // 0x08
};

struct Message_14140E190
{
    void* pVtable;                  // 0x00
    void* pArena;                   // 0x08
    int nUnknownSize;               // 0x10
    char aUnknown14[0x1C];          // 0x14
    unsigned int nHasBits;          // 0x30
    int nCachedSize;                // 0x34
    String_14140E190* pFirst;       // 0x38
    String_14140E190* pSecond;      // 0x40
    Inner_14140E190* pInner;        // 0x48
};

static inline int VarintSize32(unsigned int nValue)
{
    if (nValue < 0x80) return 1;
    if (nValue < 0x4000) return 2;
    if (nValue < 0x200000) return 3;
    if (nValue < 0x10000000) return 4;
    return 5;
}

// Computes the message's encoded size and caches it.
// 0x000000014140E190
int sub_000000014140E190(Message_14140E190* pMessage)
{
    int nSize = 0;
    unsigned int nBits = pMessage->nHasBits;
    if (nBits & 0xFF)
    {
        if (nBits & 1)
            nSize += 1 + sub_0000000140A6BCC0(pMessage->pFirst);
        if (nBits & 2)
            nSize += 1 + sub_0000000140A6BCC0(pMessage->pSecond);
        if (nBits & 4)
        {
            unsigned int nLength = pMessage->pInner->nValue;
            nSize += 1 + VarintSize32(nLength) + nLength;
        }
    }
    nSize += pMessage->nUnknownSize;
    pMessage->nCachedSize = nSize;
    return nSize;
}
