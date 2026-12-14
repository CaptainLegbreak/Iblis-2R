// Protobuf ByteSize: a string field (tag byte, length varint, bytes) and a 64-bit fixed field (tag byte and 8 bytes)
// when present, plus any unknown fields; caches the result.
struct UnknownFields_141206990
{
    void* p00;
    void* pCount;                   // 0x08, non-null when fields are present
};

struct UnknownFieldSet_141206990
{
    UnknownFields_141206990* pFields;

    bool empty() const { return pFields == 0 || pFields->pCount == 0; }
};
int sub_0000000140A6CFB0(const UnknownFieldSet_141206990* pUnknown);   // 0x0000000140A6CFB0

struct ProtoString_141206990
{
    char* pData;                    // 0x00
    unsigned int nSize;             // 0x08
};

inline int VarintSize32_141206990(unsigned int nValue)
{
    if (nValue < (1u << 7))
        return 1;
    else if (nValue < (1u << 14))
        return 2;
    else if (nValue < (1u << 21))
        return 3;
    else if (nValue < (1u << 28))
        return 4;
    else
        return 5;
}

inline int StringSize_141206990(const ProtoString_141206990& tValue)
{
    return VarintSize32_141206990(tValue.nSize) + tValue.nSize;
}

struct Message_141206990
{
    void* pVtbl;
    UnknownFieldSet_141206990 tUnknown;     // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_141206990* pName;           // 0x18
    unsigned long long nValue;              // 0x20
};

// 0x0000000141206990
int sub_0000000141206990(Message_141206990* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal += 1 + StringSize_141206990(*pThis->pName);
        if (pThis->nHasBits & 2)
            nTotal += 1 + 8;
    }
    if (!pThis->tUnknown.empty())
        nTotal += sub_0000000140A6CFB0(&pThis->tUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
