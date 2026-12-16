struct String_00000001413DAFE0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
};

struct Message_00000001413DAFE0
{
    void* pVtbl;
    String_00000001413DAFE0 tUnknownFields;   // 0x08
    char aUnk18[0x30 - 0x18];
    unsigned int nHasBits;                    // 0x30
    int nCachedSize;                          // 0x34
    String_00000001413DAFE0* pBytes;          // 0x38

    bool HasBytes() const { return (nHasBits & 1) != 0; }
    int ByteSize();
};

inline int VarintSize32_00000001413DAFE0(unsigned int nValue)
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

// Lite message size for one bytes field (tag byte, length varint and the bytes, when set) plus the unknown-field
// bytes; caches the total.
// 0x00000001413DAFE0
int Message_00000001413DAFE0::ByteSize()
{
    int nTotal = 0;
    if (nHasBits & 0xFF)
    {
        if (HasBytes())
        {
            const unsigned int nSize = static_cast<unsigned int>(pBytes->nSize);
            nTotal += 1 + VarintSize32_00000001413DAFE0(nSize) + nSize;
        }
    }
    nTotal += static_cast<int>(tUnknownFields.nSize);
    nCachedSize = nTotal;
    return nTotal;
}
