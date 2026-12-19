struct Unknown_14074CA20 { char prefix[8]; unsigned long long count; };
int Size(Unknown_14074CA20**);   // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long);   // 0x0000000140A6BCC0

struct Message_141196460
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    unsigned int nField18;                  // 0x18
    unsigned int nField1C;                  // 0x1C
    unsigned long long nField20;            // 0x20
    unsigned int nField28;                  // 0x28
};

inline unsigned VarintSize32(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

// Computes the message's encoded size, caches it, and returns its size as a length-delimited field (the size
// prefix included).
// 0x0000000141196460
unsigned sub_0000000141196460(Message_141196460* pMessage)
{
    unsigned nTotal = 0;
    unsigned nHasBits = pMessage->nHasBits;
    if (static_cast<unsigned char>(nHasBits))
    {
        if (nHasBits & 1)
            nTotal += 1 + VarintSize32(pMessage->nField18);
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
            nTotal += 1 + VarintSize32(pMessage->nField1C);
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 1 + VarintSize32(pMessage->nField28);
        if (static_cast<unsigned char>(nHasBits >> 3) & 1)
            nTotal += 1 + VarintSize64(pMessage->nField20);
    }
    if (pMessage->pUnknown && pMessage->pUnknown->count)
        nTotal += Size(&pMessage->pUnknown);
    pMessage->nCachedSize = nTotal;
    return nTotal + VarintSize32(nTotal);
}
