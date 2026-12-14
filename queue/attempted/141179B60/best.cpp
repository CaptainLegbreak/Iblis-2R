struct Node_0000000141179B60
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141179B60
{
    Node_0000000141179B60* pNode;
    int UnknownFieldsSize();   // 0x0000000140A6CFB0
};

struct Message_0000000141179B60
{
    void* pVtbl;
    Metadata_0000000141179B60 tMetadata;   // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14

    bool HasBit(int nBit) const { return ((nHasBits >> nBit) & 1) != 0; }
    int ByteSize();
};

// Lite message size for four fixed 32-bit fields (a tag byte and four value bytes each, when set), then any unknown
// fields; caches the total.
// 0x0000000141179B60
int Message_0000000141179B60::ByteSize()
{
    int nTotal = 0;
    if (nHasBits & 0xFF)
    {
        if (HasBit(0))
            nTotal += 1 + 4;
        if (HasBit(1))
            nTotal += 1 + 4;
        if (HasBit(2))
            nTotal += 1 + 4;
        if (HasBit(3))
            nTotal += 1 + 4;
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.UnknownFieldsSize();
    nCachedSize = nTotal;
    return nTotal;
}
