// google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual<T> (protobuf 2.6, wire_format_lite_inl.h) for a
// message of one optional uint64 (field 1), with T::MergePartialFromCodedStream (protoc 2.6, optimize_for
// SPEED) inlined into it. LTCG also inlined CodedInputStream::ReadVarint32Fallback and PopLimit from
// coded_stream.cc; they are written below as protobuf 2.6 has them. Not original form: the CodedInputStream
// members are free functions taking the stream, and std::pair is a local struct.

typedef unsigned char uint8;
typedef signed char int8;
typedef unsigned int uint32;

struct CodedInputStream_14071CA30
{
    void* input_;                           // 0x00
    const uint8* buffer_;                   // 0x08
    const uint8* buffer_end_;               // 0x10
    int total_bytes_read_;                  // 0x18
    int overflow_bytes_;                    // 0x1C
    uint32 last_tag_;                       // 0x20
    bool legitimate_message_end_;           // 0x24
    bool aliasing_enabled_;                 // 0x25
    int current_limit_;                     // 0x28
    int buffer_size_after_limit_;           // 0x2C
    int total_bytes_limit_;                 // 0x30
    int total_bytes_warning_threshold_;     // 0x34
    int recursion_depth_;                   // 0x38
    int recursion_limit_;                   // 0x3C
};

struct UnknownFieldSet_14071CA30
{
    void* fields_;
};

struct Message_14071CA30
{
    void* vftable;                          // 0x00
    UnknownFieldSet_14071CA30 _unknown_fields_; // 0x08
    uint32 _has_bits_[1];                   // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long value_;              // 0x18
};

typedef CodedInputStream_14071CA30 CodedInputStream;

const uint8* sub_0000000140A6AFF0(const uint8* buffer, unsigned long long* value);                   // 0x0000000140A6AFF0
bool sub_0000000140A6B230(CodedInputStream* input, unsigned long long* value);                        // 0x0000000140A6B230
int sub_0000000140A6AE90(CodedInputStream* input, int byte_limit);                        // 0x0000000140A6AE90
uint32 sub_0000000140A6B080(CodedInputStream* input);                                     // 0x0000000140A6B080
bool sub_0000000140A6C870(CodedInputStream* input, uint32 tag, UnknownFieldSet_14071CA30* unknown_fields); // 0x0000000140A6C870

// std::pair, std::make_pair and std::min as the STL has them (units here take no STL headers)
template <class T1, class T2>
struct Pair_14071CA30
{
    T1 first;
    T2 second;
    Pair_14071CA30(const T1& a, const T2& b) : first(a), second(b) {}
};

template <class T1, class T2>
inline Pair_14071CA30<T1, T2> MakePair_14071CA30(T1 a, T2 b)
{
    return Pair_14071CA30<T1, T2>(a, b);
}

template <class T>
inline const T& Min_14071CA30(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

static inline int BufferSize(CodedInputStream* input)
{
    return (int)(input->buffer_end_ - input->buffer_);
}

static inline void Advance(CodedInputStream* input, int amount)
{
    input->buffer_ += amount;
}

static inline bool ReadVarint64(CodedInputStream* input, unsigned long long* value)
{
    if (input->buffer_ < input->buffer_end_ && *input->buffer_ < 0x80)
    {
        *value = *input->buffer_;
        Advance(input, 1);
        return true;
    }
    else
    {
        return sub_0000000140A6B230(input, value);
    }
}

static inline bool ReadVarint32Slow(CodedInputStream* input, uint32* value)
{
    unsigned long long result;
    if (!sub_0000000140A6B230(input, &result))
        return false;
    *value = (uint32)result;
    return true;
}

static inline bool ReadVarint32Fallback(CodedInputStream* input, uint32* value)
{
    // LTCG inlined this from coded_stream.cc after the caller was optimised: the result comes back through a
    // temporary, so the caller keeps its own copy in a register (not original form)
    unsigned long long temp;
    if (BufferSize(input) >= 10 ||
        (input->buffer_end_ > input->buffer_ && !(input->buffer_end_[-1] & 0x80)))
    {
        const uint8* end = sub_0000000140A6AFF0(input->buffer_, &temp);
        if (end == nullptr)
            return false;
        *value = (uint32)temp;
        input->buffer_ = end;
        return true;
    }
    else
    {
        uint32 temp32;
        bool result = ReadVarint32Slow(input, &temp32);
        *value = temp32;
        return result;
    }
}

static inline bool ReadVarint32(CodedInputStream* input, uint32* value)
{
    if (input->buffer_ < input->buffer_end_ && *input->buffer_ < 0x80)
    {
        *value = *input->buffer_;
        Advance(input, 1);
        return true;
    }
    else
    {
        return ReadVarint32Fallback(input, value);
    }
}

static inline Pair_14071CA30<uint32, bool> ReadTagWithCutoff(CodedInputStream* input, uint32 cutoff)
{
    if (input->buffer_ < input->buffer_end_)
    {
        if (static_cast<int8>(input->buffer_[0]) > 0)
        {
            const uint32 kMax1ByteVarint = 0x7f;
            uint32 tag = input->last_tag_ = input->buffer_[0];
            Advance(input, 1);
            return MakePair_14071CA30(tag, cutoff >= kMax1ByteVarint || tag <= cutoff);
        }
    }
    input->last_tag_ = sub_0000000140A6B080(input);
    return MakePair_14071CA30(input->last_tag_, static_cast<uint32>(input->last_tag_ - 1) < cutoff);
}

static inline bool ExpectTag(CodedInputStream* input, uint32 expected)
{
    if (input->buffer_ < input->buffer_end_ && input->buffer_[0] == expected)
    {
        Advance(input, 1);
        return true;
    }
    return false;
}

static inline bool ExpectAtEnd(CodedInputStream* input)
{
    if (input->buffer_ == input->buffer_end_ &&
        ((input->buffer_size_after_limit_ != 0) || (input->total_bytes_read_ == input->current_limit_)))
    {
        input->last_tag_ = 0;
        input->legitimate_message_end_ = true;
        return true;
    }
    else
    {
        return false;
    }
}

static inline bool IncrementRecursionDepth(CodedInputStream* input)
{
    ++input->recursion_depth_;
    return input->recursion_depth_ <= input->recursion_limit_;
}

static inline void DecrementRecursionDepth(CodedInputStream* input)
{
    if (input->recursion_depth_ > 0)
        --input->recursion_depth_;
}

static inline bool ConsumedEntireMessage(CodedInputStream* input)
{
    return input->legitimate_message_end_;
}

static inline void RecomputeBufferLimits(CodedInputStream* input)
{
    input->buffer_end_ += input->buffer_size_after_limit_;
    int closest_limit = Min_14071CA30(input->current_limit_, input->total_bytes_limit_);
    if (closest_limit < input->total_bytes_read_)
    {
        input->buffer_size_after_limit_ = input->total_bytes_read_ - closest_limit;
        input->buffer_end_ -= input->buffer_size_after_limit_;
    }
    else
    {
        input->buffer_size_after_limit_ = 0;
    }
}

static inline void PopLimit(CodedInputStream* input, int limit)
{
    input->current_limit_ = limit;
    RecomputeBufferLimits(input);
    input->legitimate_message_end_ = false;
}

static inline int GetTagFieldNumber(uint32 tag)
{
    return static_cast<int>(tag >> 3);
}

static inline int GetTagWireType(uint32 tag)
{
    return static_cast<int>(tag & 7);
}

static inline bool MergePartialFromCodedStream(Message_14071CA30* value, CodedInputStream* input)
{
    uint32 tag;
    for (;;)
    {
        Pair_14071CA30<uint32, bool> p = ReadTagWithCutoff(input, 127);
        tag = p.first;
        if (!p.second)
            goto handle_unusual;
        switch (GetTagFieldNumber(tag))
        {
        case 1:
        {
            if (tag == 8)
            {
                if (!ReadVarint64(input, &value->value_))
                    return false;
                value->_has_bits_[0] |= 0x1u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectAtEnd(input))
                goto success;
            break;
        }
        default:
        {
        handle_unusual:
            if (tag == 0 || GetTagWireType(tag) == 4)
                goto success;
            if (!sub_0000000140A6C870(input, tag, &value->_unknown_fields_))
                return false;
            break;
        }
        }
    }
success:
    return true;
}

// 0x000000014071CA30
bool sub_000000014071CA30(CodedInputStream* input, Message_14071CA30* value)
{
    uint32 length;
    if (!ReadVarint32(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!MergePartialFromCodedStream(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
