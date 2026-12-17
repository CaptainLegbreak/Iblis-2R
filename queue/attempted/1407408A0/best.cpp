// A generated protobuf (2.x lite) message's ByteSize(): fourteen optional fields in two has-bit bytes (strings, bools,
// uint32s and one sub-message whose ByteSize() is inlined), then the unknown fields; caches the total.
// protobuf's UnknownFieldSet and WireFormat::ComputeUnknownFieldsSize (middleware), defined here as LTCG saw them:
// they never touch r8-r11, so callers keep values there across the call.
struct UnknownField_1407408A0
{
    unsigned int number_;                   // 0x00
    unsigned int type_;                     // 0x04
    union
    {
        unsigned long long varint_;
        unsigned int fixed32_;
        unsigned long long fixed64_;
        struct LengthDelimited_1407408A0* length_delimited_;
        struct UnknownFieldSet_1407408A0* group_;
    };                                      // 0x08
};

struct LengthDelimited_1407408A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

struct FieldVector_1407408A0
{
    UnknownField_1407408A0* pData;          // 0x00
    int nSize;                              // 0x08
};

struct UnknownFieldSet_1407408A0
{
    FieldVector_1407408A0* fields_;
};

static __declspec(noinline) int sub_0000000140A6C3E0(const UnknownFieldSet_1407408A0* pSet)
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

inline int TagSize32_1407408A0(unsigned int nTag)
{
    if (nTag < (1 << 7))
        return 1;
    if (nTag < (1 << 14))
        return 2;
    if (nTag < (1 << 21))
        return 3;
    return nTag < (1 << 28) ? 4 : 5;
}

static __declspec(noinline) int sub_0000000140A6CFB0(const UnknownFieldSet_1407408A0* pUnknownFields)
{
    int nSize = 0;
    for (int i = 0; i < sub_0000000140A6C3E0(pUnknownFields); i++)
    {
        const UnknownField_1407408A0& tField = pUnknownFields->fields_->pData[i];
        switch (tField.type_)
        {
        case 0:
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 0);
            nSize += sub_0000000140A6BCC0(tField.varint_);
            break;
        case 1:
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 5);
            nSize += 4;
            break;
        case 2:
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 1);
            nSize += 8;
            break;
        case 3:
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 2);
            nSize += TagSize32_1407408A0(static_cast<unsigned int>(tField.length_delimited_->nSize));
            nSize += static_cast<int>(tField.length_delimited_->nSize);
            break;
        case 4:
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 3);
            nSize += sub_0000000140A6CFB0(tField.group_);
            nSize += TagSize32_1407408A0((tField.number_ << 3) | 4);
            break;
        }
    }
    return nSize;
}

struct Node_1407408A0
{
    void* p0;
    void* p8;
};

struct Metadata_1407408A0
{
    Node_1407408A0* pNode;

    int Size()
    {
        return sub_0000000140A6CFB0(reinterpret_cast<const UnknownFieldSet_1407408A0*>(this));
    }

    bool have_unknown_fields() const
    {
        return pNode && pNode->p8;
    }
};

struct String_1407408A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    unsigned long long size() const
    {
        return nSize;
    }
};

inline int VarintSize32_1407408A0(unsigned int nValue)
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

inline int UInt32Size_1407408A0(unsigned int nValue)
{
    return VarintSize32_1407408A0(nValue);
}

inline int StringSize_1407408A0(const String_1407408A0& tValue)
{
    return VarintSize32_1407408A0(static_cast<unsigned int>(tValue.size())) + static_cast<int>(tValue.size());
}

struct Sub_1407408A0
{
    void* pVtbl;
    Metadata_1407408A0 _internal_metadata_;     // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    String_1407408A0* f2_;                      // 0x18
    unsigned int f1_;                           // 0x20

    bool HasBit(int nIndex) const
    {
        return (_has_bits_[0] >> nIndex) & 1;
    }

    // non-original: __forceinline; LTCG inlined it into the parent's ByteSize, a unit compile keeps it out of line
    __forceinline int ByteSize()
    {
        int total_size = 0;

        if (_has_bits_[0 / 32] & 255u)
        {
            // optional uint32 f1 = 1;
            if (HasBit(0))
            {
                total_size += 1 + UInt32Size_1407408A0(f1_);
            }
            // optional string f2 = 2;
            if (HasBit(1))
            {
                total_size += 1 + StringSize_1407408A0(*f2_);
            }
        }
        if (_internal_metadata_.have_unknown_fields())
        {
            total_size += _internal_metadata_.Size();
        }
        _cached_size_ = total_size;
        return total_size;
    }
};

inline int MessageSizeNoVirtual_1407408A0(Sub_1407408A0& tValue)
{
    int nSize = tValue.ByteSize();
    return VarintSize32_1407408A0(static_cast<unsigned int>(nSize)) + nSize;
}

struct Message_1407408A0
{
    void* pVtbl;
    Metadata_1407408A0 _internal_metadata_;     // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    String_1407408A0* f0_;                      // 0x18
    String_1407408A0* f1_;                      // 0x20
    bool f2_;                                   // 0x28
    bool f3_;                                   // 0x29
    bool f4_;                                   // 0x2A
    bool f7_;                                   // 0x2B
    unsigned int f5_;                           // 0x2C
    String_1407408A0* f6_;                      // 0x30
    Sub_1407408A0* f8_;                         // 0x38
    unsigned int f9_;                           // 0x40
    unsigned int f10_;                          // 0x44
    String_1407408A0* f12_;                     // 0x48
    unsigned int f11_;                          // 0x50
    unsigned int f13_;                          // 0x54

    Sub_1407408A0& f8() const;
    int ByteSize();

    bool HasBit(int nIndex) const
    {
        return (_has_bits_[0] >> nIndex) & 1;
    }
};

extern Message_1407408A0* g_0000000141DDCE18;   // 0x0000000141DDCE18
// iblis: differs this message's default instance; the other units only delete it through a base type

inline Sub_1407408A0& Message_1407408A0::f8() const
{
    return f8_ != 0 ? *f8_ : *g_0000000141DDCE18->f8_;
}

// 0x00000001407408A0
int Message_1407408A0::ByteSize()
{
    int total_size = 0;

    if (_has_bits_[0 / 32] & 255u)
    {
        if (HasBit(0))
            total_size += 1 + StringSize_1407408A0(*f0_);
        if (HasBit(1))
            total_size += 1 + StringSize_1407408A0(*f1_);
        if (HasBit(2))
            total_size += 1 + 1;
        if (HasBit(3))
            total_size += 1 + 1;
        if (HasBit(4))
            total_size += 1 + 1;
        if (HasBit(5))
            total_size += 1 + UInt32Size_1407408A0(f5_);
        if (HasBit(6))
            total_size += 1 + StringSize_1407408A0(*f6_);
        if (HasBit(7))
            total_size += 1 + 1;
    }
    if (_has_bits_[8 / 32] & (255u << (8 % 32)))
    {
        if (HasBit(8))
            total_size += 1 + MessageSizeNoVirtual_1407408A0(f8());
        if (HasBit(9))
            total_size += 1 + UInt32Size_1407408A0(f9_);
        if (HasBit(10))
            total_size += 1 + UInt32Size_1407408A0(f10_);
        if (HasBit(11))
            total_size += 1 + UInt32Size_1407408A0(f11_);
        if (HasBit(12))
            total_size += 1 + StringSize_1407408A0(*f12_);
        if (HasBit(13))
            total_size += 1 + UInt32Size_1407408A0(f13_);
    }
    if (_internal_metadata_.have_unknown_fields())
    {
        total_size += _internal_metadata_.Size();
    }
    _cached_size_ = total_size;
    return total_size;
}
