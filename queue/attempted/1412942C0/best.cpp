// Generated protobuf 2.6 ByteSize(): an optional bool (field 1) and an optional int32 (field 2), then the unknown fields; caches the size.

struct UnknownField;

struct UnknownFieldVector
{
    UnknownField* pData;       // +0x00
    unsigned long long nSize;  // +0x08

    bool empty() const { return nSize == 0; }
};

struct UnknownFieldSet
{
    UnknownFieldVector* fields_;

    bool empty() const { return fields_ == nullptr || fields_->empty(); }
};

int sub_0000000140A6CFB0(const UnknownFieldSet& unknown_fields);   // 0x0000000140A6CFB0

// coded_stream.cc, inlined by LTCG
inline int VarintSize32Fallback(unsigned int value)
{
    if (value < (1 << 14))
        return 2;
    else if (value < (1 << 21))
        return 3;
    else if (value < (1 << 28))
        return 4;
    else
        return 5;
}

inline int VarintSize32(unsigned int value)
{
    if (value < (1 << 7))
        return 1;
    else
        return VarintSize32Fallback(value);
}

inline int Int32Size(int value)
{
    if (value < 0)
        return 10;
    else
        return VarintSize32(static_cast<unsigned int>(value));
}

struct sub_00000001412942C0_Message
{
    void* pVtbl;                              // +0x00
    UnknownFieldSet _unknown_fields_;         // +0x08
    unsigned int _has_bits_[1];               // +0x10
    mutable int _cached_size_;                // +0x14
    bool flag_;                               // +0x18
    int value_;                               // +0x1C

    bool has_flag() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    bool has_value() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    int value() const { return value_; }
    const UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }

    int ByteSize() const;
};

// 0x00000001412942C0
int sub_00000001412942C0_Message::ByteSize() const
{
    int total_size = 0;

    if (_has_bits_[0 / 32] & (0xffu << (0 % 32)))
    {
        if (has_flag())
            total_size += 1 + 1;

        if (has_value())
            total_size += 1 + Int32Size(this->value());
    }
    if (!unknown_fields().empty())
        total_size += sub_0000000140A6CFB0(unknown_fields());
    _cached_size_ = total_size;
    return total_size;
}
