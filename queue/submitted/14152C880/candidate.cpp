// Generated protobuf ByteSize for a message with an int32 (field 1) and a fixed32/float (field 2):
// sums the tag+value sizes of the fields that are set, adds the size at 0x10 and caches the result.

static inline int VarintSize32(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

static inline int Int32Size(int n)
{
    if (n < 0) return 10;
    return VarintSize32(n);
}

struct Msg_000000014152C880
{
    void* pVtbl;                // 0x00
    void* pMetadata;            // 0x08
    int nExtraSize;             // 0x10
    int n14;
    void* p18;
    void* p20;
    void* p28;
    unsigned int aHasBits[1];   // 0x30
    int nCachedSize;            // 0x34
    int nValue;                 // 0x38
    float fValue;               // 0x3C
};

// 0x000000014152C880
int sub_000000014152C880(Msg_000000014152C880* m)
{
    int nTotal = 0;
    unsigned int nBits = m->aHasBits[0];
    if (nBits & 0xFFu)
    {
        if (nBits & 1)
            nTotal = 1 + Int32Size(m->nValue);
        bool bHasFloat = (nBits >> 1) & 1;
        if (bHasFloat)
            nTotal += 5;
    }
    nTotal += m->nExtraSize;
    m->nCachedSize = nTotal;
    return nTotal;
}
