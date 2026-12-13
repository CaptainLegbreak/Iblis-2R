static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

struct SubMessage_141521CB0
{
    void* pVtbl;                            // 0x00
    int nCachedSize;                        // 0x08
};

struct Message_141521CB0
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    int nBaseSize;                 // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned nHasBits;                      // 0x30
    int nCachedSize;                        // 0x34
    SubMessage_141521CB0* pSub;             // 0x38

    bool HasSub() const { return ((nHasBits >> 0) & 1) != 0; }
    bool HasSecond() const { return ((nHasBits >> 1) & 1) != 0; }
    bool HasThird() const { return ((nHasBits >> 2) & 1) != 0; }
};

// Byte size of a message with one sub-message field and two fixed-size fields on top of its base size; caches and returns it.
// 0x0000000141521CB0
int sub_0000000141521CB0(Message_141521CB0* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (pThis->HasSub())
        {
            unsigned nSize = pThis->pSub->nCachedSize;
            nTotal += 1 + VarintSize(nSize) + nSize;
        }
        if (pThis->HasSecond())
            nTotal += 3;
        if (pThis->HasThird())
            nTotal += 6;
    }
    nTotal += pThis->nBaseSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
