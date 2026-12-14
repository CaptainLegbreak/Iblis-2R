// Computes the serialized size: one embedded message field (tag byte, length varint, body) plus any unknown fields, and caches it.
struct UnknownFieldSet_14074CAC0
{
    void* p00;                              // 0x00
    long long nCount;                       // 0x08
};

int sub_0000000140A6CFB0(UnknownFieldSet_14074CAC0** ppUnknownFields);   // 0x0000000140A6CFB0

struct Child_14074CAC0
{
    void* pVtbl;                            // 0x00
    unsigned int nCachedSize;               // 0x08
};

struct Message_14074CAC0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14074CAC0* pUnknownFields;   // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Child_14074CAC0* pChild;                // 0x18
};

inline int VarintSize32(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    if (nValue < 0x10000000)
        return 4;
    return 5;
}

// 0x000000014074CAC0
int sub_000000014074CAC0(Message_14074CAC0* pThis)
{
    int nSize = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            unsigned int nChildSize = pThis->pChild->nCachedSize;
            nSize = 1 + VarintSize32(nChildSize) + nChildSize;
        }
    }
    if (pThis->pUnknownFields && pThis->pUnknownFields->nCount)
        nSize += sub_0000000140A6CFB0(&pThis->pUnknownFields);
    pThis->nCachedSize = nSize;
    return nSize;
}
