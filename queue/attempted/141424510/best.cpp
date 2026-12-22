int sub_00000001413F6E80(void* pChild);   // 0x00000001413F6E80

inline unsigned VarintFallback_0000000141424510(unsigned n)
{
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

inline unsigned Varint_0000000141424510(unsigned n)
{
    if (n < 0x80)
        return 1;
    return VarintFallback_0000000141424510(n);
}

inline unsigned LengthDelimited_0000000141424510(unsigned n)
{
    return Varint_0000000141424510(n) + n;
}

struct Child_0000000141424510
{
    void* pVtbl;                        // 0x00
    unsigned int nCachedSize;           // 0x08
};

struct Message_0000000141424510
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    Child_0000000141424510* pChild;     // 0x38
    void** ppItems;                     // 0x40
    int nItems;                         // 0x48

    __forceinline unsigned ByteSize();
};

__forceinline unsigned Message_0000000141424510::ByteSize()
{
    unsigned nTotal = 0;
    unsigned nFlags = nHasBits;
    if (static_cast<unsigned char>(nFlags) & ((nFlags & 0xff) != 0))
    {
        unsigned nSize = pChild->nCachedSize;
        nTotal = 1 + LengthDelimited_0000000141424510(nSize);
    }
    nTotal += nItems;
    for (int i = 0; i < nItems; i++)
        nTotal += sub_00000001413F6E80(ppItems[i]);
    nTotal += nExtraSize;
    nCachedSize = nTotal;
    return nTotal;
}

// MessageSizeNoVirtual for a message whose ByteSize is inlined: an optional sub-message (field 1, by its cached
// size) and a repeated sub-message field sized by sub_00000001413F6E80, plus the size already recorded at +0x10.
// Stores the total as the cached size and returns it with its length prefix.
// 0x0000000141424510
unsigned sub_0000000141424510(Message_0000000141424510* pThis, int nUnused)
{
    return LengthDelimited_0000000141424510(pThis->ByteSize());
}
