// protobuf's UnknownFieldSet and WireFormat::ComputeUnknownFieldsSize (middleware), defined here as LTCG saw them:
// they never touch r8-r11, so callers keep values there across the call.
struct UnknownField_14122B250
{
    unsigned int number_;                   // 0x00
    unsigned int type_;                     // 0x04
    union
    {
        unsigned long long varint_;
        unsigned int fixed32_;
        unsigned long long fixed64_;
        struct LengthDelimited_14122B250* length_delimited_;
        struct UnknownFieldSet_14122B250* group_;
    };                                      // 0x08
};

struct LengthDelimited_14122B250
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct FieldVector_14122B250
{
    UnknownField_14122B250* pData;          // 0x00
    int nSize;                              // 0x08
};

struct UnknownFieldSet_14122B250
{
    FieldVector_14122B250* fields_;
};

static __declspec(noinline) int sub_0000000140A6C3E0(const UnknownFieldSet_14122B250* pSet)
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

inline int TagSize32_14122B250(unsigned int nTag)
{
    if (nTag < (1 << 7))
        return 1;
    if (nTag < (1 << 14))
        return 2;
    if (nTag < (1 << 21))
        return 3;
    return nTag < (1 << 28) ? 4 : 5;
}

static __declspec(noinline) int sub_0000000140A6CFB0(const UnknownFieldSet_14122B250* pUnknownFields)
{
    int nSize = 0;
    for (int i = 0; i < sub_0000000140A6C3E0(pUnknownFields); i++)
    {
        const UnknownField_14122B250& tField = pUnknownFields->fields_->pData[i];
        switch (tField.type_)
        {
        case 0:
            nSize += TagSize32_14122B250((tField.number_ << 3) | 0);
            nSize += sub_0000000140A6BCC0(tField.varint_);
            break;
        case 1:
            nSize += TagSize32_14122B250((tField.number_ << 3) | 5);
            nSize += 4;
            break;
        case 2:
            nSize += TagSize32_14122B250((tField.number_ << 3) | 1);
            nSize += 8;
            break;
        case 3:
            nSize += TagSize32_14122B250((tField.number_ << 3) | 2);
            nSize += TagSize32_14122B250(static_cast<unsigned int>(tField.length_delimited_->nSize));
            nSize += static_cast<int>(tField.length_delimited_->nSize);
            break;
        case 4:
            nSize += TagSize32_14122B250((tField.number_ << 3) | 3);
            nSize += sub_0000000140A6CFB0(tField.group_);
            nSize += TagSize32_14122B250((tField.number_ << 3) | 4);
            break;
        }
    }
    return nSize;
}

struct Node_14122B250
{
    void* p0;
    void* p8;
};

struct Metadata_14122B250
{
    Node_14122B250* pNode;

    int Size()
    {
        return sub_0000000140A6CFB0(reinterpret_cast<const UnknownFieldSet_14122B250*>(this));
    }

    bool have_unknown_fields() const
    {
        return pNode && pNode->p8;
    }
};

struct String_14122B250
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    unsigned long long size() const
    {
        return nSize;
    }
};

inline int VarintSize32_14122B250(unsigned int nValue)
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

inline int UInt32Size_14122B250(unsigned int nValue)
{
    return VarintSize32_14122B250(nValue);
}

inline int StringSize_14122B250(const String_14122B250& tValue)
{
    return VarintSize32_14122B250(static_cast<unsigned int>(tValue.size())) + static_cast<int>(tValue.size());
}

struct Message_14122B250
{
    void* pVtbl;
    Metadata_14122B250 _internal_metadata_;     // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    unsigned long long f1_;                     // 0x18
    String_14122B250* f2_;                      // 0x20
    unsigned long long f3_;                     // 0x28
    unsigned long long f4_;                     // 0x30

    int ByteSize();
};

// A generated protobuf (2.x lite) message's ByteSize(): an int64, a string and two more int64 fields under one has-bit
// byte, then the unknown fields; caches the total.
// 0x000000014122B250
int Message_14122B250::ByteSize()
{
    int total_size = 0;
    if (_has_bits_[0] & 0xFF)
    {
        if (_has_bits_[0] & 1)
            total_size += 1 + sub_0000000140A6BCC0(f1_);
        if (_has_bits_[0] & 2)
            total_size += 1 + StringSize_14122B250(*f2_);
        if (_has_bits_[0] & 4)
            total_size += 1 + sub_0000000140A6BCC0(f3_);
        if (_has_bits_[0] & 8)
            total_size += 1 + sub_0000000140A6BCC0(f4_);
    }
    if (_internal_metadata_.have_unknown_fields())
        total_size += _internal_metadata_.Size();
    _cached_size_ = total_size;
    return total_size + VarintSize32_14122B250(total_size);
}
