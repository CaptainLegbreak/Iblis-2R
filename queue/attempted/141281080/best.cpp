// Computes the serialized size of a generated protobuf message whose oneof holds a string (field 1) or a uint32
// (field 2), adds the unknown fields and caches the total at +0x14.

struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct String_141281080
{
    char* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};

int UnknownFieldsSize(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

inline int VarintSize32_141281080(unsigned int nValue)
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

struct Message_141281080
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    union
    {
        String_141281080* pText;
        unsigned int nValue;
    };                                      // 0x18
    int aOneofCase[1];                      // 0x20

    int ByteSize();
};

// 0x0000000141281080
int Message_141281080::ByteSize()
{
    int nSize = 0;
    switch (aOneofCase[0])
    {
    case 1:
    {
        unsigned int nLength = pText->nSize;
        nSize = 1 + VarintSize32_141281080(nLength) + nLength;
        break;
    }
    case 2:
        nSize = 1 + VarintSize32_141281080(nValue);
        break;
    }
    if (pUnknown && pUnknown->p8)
        nSize += UnknownFieldsSize(&pUnknown);
    nCachedSize = nSize;
    return nSize;
}
