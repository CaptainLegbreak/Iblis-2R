// A generated protobuf (2.x lite) message's ByteSize(): fourteen optional fields in two has-bit bytes (strings, bools,
// uint32s and one sub-message whose ByteSize() is inlined), then the unknown fields; caches the total.
// protobuf's UnknownFieldSet and WireFormat::ComputeUnknownFieldsSize (middleware), defined here as LTCG saw them:
// they never touch r8-r11, so callers keep values there across the call.
struct UnknownField_140718670
{
    unsigned int number_;                   // 0x00
    unsigned int type_;                     // 0x04
    union
    {
        unsigned long long varint_;
        unsigned int fixed32_;
        unsigned long long fixed64_;
        struct LengthDelimited_140718670* length_delimited_;
        struct UnknownFieldSet_140718670* group_;
    };                                      // 0x08
};

struct LengthDelimited_140718670
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct FieldVector_140718670
{
    UnknownField_140718670* pData;          // 0x00
    int nSize;                              // 0x08
};

struct UnknownFieldSet_140718670
{
    FieldVector_140718670* fields_;
};

static __declspec(noinline) int sub_0000000140A6C3E0(const UnknownFieldSet_140718670* pSet)
{
    return pSet->fields_ == 0 ? 0 : pSet->fields_->nSize;
}

static __declspec(noinline) int sub_0000000140A6BCC0(unsigned long long nValue)
{
    if (nValue < (1ull << 35))
    {
        if (nValue < (1ull << 7))
            return 1;
        if (nValue < (1ull << 14))
            return 2;
        if (nValue < (1ull << 21))
            return 3;
        return nValue < (1ull << 28) ? 4 : 5;
    }
    if (nValue < (1ull << 42))
        return 6;
    if (nValue < (1ull << 49))
        return 7;
    if (nValue < (1ull << 56))
        return 8;
    return nValue < (1ull << 63) ? 9 : 10;
}

inline int TagSize32_140718670(unsigned int nTag)
{
    if (nTag < (1 << 7))
        return 1;
    if (nTag < (1 << 14))
        return 2;
    if (nTag < (1 << 21))
        return 3;
    return nTag < (1 << 28) ? 4 : 5;
}

static __declspec(noinline) int sub_0000000140A6CFB0(const UnknownFieldSet_140718670* pUnknownFields)
{
    int nSize = 0;
    for (int i = 0; i < sub_0000000140A6C3E0(pUnknownFields); i++)
    {
        const UnknownField_140718670& tField = pUnknownFields->fields_->pData[i];
        switch (tField.type_)
        {
        case 0:
            nSize += TagSize32_140718670((tField.number_ << 3) | 0);
            nSize += sub_0000000140A6BCC0(tField.varint_);
            break;
        case 1:
            nSize += TagSize32_140718670((tField.number_ << 3) | 5);
            nSize += 4;
            break;
        case 2:
            nSize += TagSize32_140718670((tField.number_ << 3) | 1);
            nSize += 8;
            break;
        case 3:
            nSize += TagSize32_140718670((tField.number_ << 3) | 2);
            nSize += TagSize32_140718670(static_cast<unsigned int>(tField.length_delimited_->nSize));
            nSize += static_cast<int>(tField.length_delimited_->nSize);
            break;
        case 4:
            nSize += TagSize32_140718670((tField.number_ << 3) | 3);
            nSize += sub_0000000140A6CFB0(tField.group_);
            nSize += TagSize32_140718670((tField.number_ << 3) | 4);
            break;
        }
    }
    return nSize;
}

struct Node_140718670
{
    void* p0;
    void* p8;
};

struct Metadata_140718670
{
    Node_140718670* pNode;
    int Size()
    {
        return sub_0000000140A6CFB0(reinterpret_cast<const UnknownFieldSet_140718670*>(this));
    }
};

struct Message_140718670
{
    void* pVtbl;                        // 0x00
    Metadata_140718670 tMetadata;       // 0x08
    unsigned int nHasBits;              // 0x10
    int nCachedSize;                    // 0x14
    unsigned int nFirst;                // 0x18
    char aPad1C[4];
    unsigned int nSecond;               // 0x20
};

inline int Varint_140718670(unsigned int nValue)
{
    int nSize;
    if (nValue < (1 << 7))
        nSize = 1;
    else if (nValue < (1 << 14))
        nSize = 2;
    else if (nValue < (1 << 21))
        nSize = 3;
    else
        nSize = nValue < (1 << 28) ? 4 : 5;
    return nSize;
}

// Serialized size of the message with its length prefix; caches the message size.
// 0x0000000140718670
int sub_0000000140718670(Message_140718670* pThis)
{
    int nTotal = 0;
    unsigned nHasBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nHasBits))
    {
        nTotal = (nHasBits & 1) * 2;
        if (static_cast<unsigned char>(nHasBits >> 1) & 1)
            nTotal += 1 + Varint_140718670(pThis->nFirst);
        if (static_cast<unsigned char>(nHasBits >> 2) & 1)
            nTotal += 2;
        if (static_cast<unsigned char>(nHasBits >> 3) & 1)
            nTotal += 2;
        if (static_cast<unsigned char>(nHasBits >> 4) & 1)
            nTotal += 1 + Varint_140718670(pThis->nSecond);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return Varint_140718670(static_cast<unsigned int>(nTotal)) + nTotal;
}
