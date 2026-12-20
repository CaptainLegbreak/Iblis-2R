// Byte size of a protobuf message with eight optional one-byte fields (two bytes each with the tag) and unknown
// fields; caches it and returns it with its varint length prefix.
struct Unknown_14074CA20
{
    void* p0;
    void* p8;
};

int Size(Unknown_14074CA20**);   // 0x0000000140A6CFB0

struct Message_14118F360
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14

    int ByteSize();
};

inline int VarintSize32(unsigned int nValue)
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

// 0x000000014118F360
int Message_14118F360::ByteSize()
{
    int nSize = 0;
    unsigned int nBits = nHasBits;
    if (nBits & 0xFF)
    {
        if ((nBits >> 0) & 1)
            nSize += 1 + 1;
        if ((nBits >> 1) & 1)
            nSize += 1 + 1;
        if ((nBits >> 2) & 1)
            nSize += 1 + 1;
        if ((nBits >> 3) & 1)
            nSize += 1 + 1;
        if ((nBits >> 4) & 1)
            nSize += 1 + 1;
        if ((nBits >> 5) & 1)
            nSize += 1 + 1;
        if ((nBits >> 6) & 1)
            nSize += 1 + 1;
        if ((nBits >> 7) & 1)
            nSize += 1 + 1;
    }
    if (pUnknown && pUnknown->p8)
        nSize += Size(&pUnknown);
    nCachedSize = nSize;
    return VarintSize32(nSize) + nSize;
}
