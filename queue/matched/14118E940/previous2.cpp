// google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual<T> (protobuf 2.6, wire_format_lite_inl.h) for a
// message of one optional uint64 (field 1), with T::MergePartialFromCodedStream (protoc 2.6, optimize_for
// SPEED) inlined into it. LTCG also inlined CodedInputStream::ReadVarint32Fallback and PopLimit from
// coded_stream.cc; they are written below as protobuf 2.6 has them. Not original form: the CodedInputStream
// members are free functions taking the stream, and std::pair is a local struct.

typedef unsigned char uint8;
typedef signed char int8;
typedef unsigned int uint32;

struct CodedInput_14122C5C0
{
    void* pUnk00;                           // 0x00
    const uint8* pCur;                   // 0x08
    const uint8* pEnd;               // 0x10
    int nTotalBytesRead;                  // 0x18
    int overflow_bytes_;                    // 0x1C
    uint32 nLastTag;                       // 0x20
    bool bLegitimateEnd;           // 0x24
    bool aliasing_enabled_;                 // 0x25
    int nCurrentLimit;                     // 0x28
    int nBufferSizeAfterLimit;           // 0x2C
    int total_bytes_limit_;                 // 0x30
    int total_bytes_warning_threshold_;     // 0x34
    int recursion_depth_;                   // 0x38
    int recursion_limit_;                   // 0x3C
};

struct UnknownFieldSet_14071CA30
{
    void* fields_;
};

struct Message_14118E940
{
    void* vftable;                          // 0x00
    UnknownFieldSet_14071CA30 _unknown_fields_; // 0x08
    uint32 _has_bits_[1];                   // 0x10
    int _cached_size_;                      // 0x14
    double x_;                              // 0x18
    double y_;                              // 0x20
};

typedef CodedInput_14122C5C0 CodedInputStream;

const uint8* ReadVarint32FromArray(const uint8* buffer, unsigned long long* value);                   // 0x0000000140A6AFF0
bool sub_0000000140A6B230(void* input, unsigned long long* value);                        // 0x0000000140A6B230
int sub_0000000140A6AE90(CodedInputStream* input, int byte_limit);                        // 0x0000000140A6AE90
uint32 sub_0000000140A6B080(CodedInputStream* input);                                     // 0x0000000140A6B080
bool sub_0000000140A6C3F0(CodedInputStream* input, double* value);                        // 0x0000000140A6C3F0
bool sub_0000000140A6C870(CodedInputStream* input, uint32 tag, UnknownFieldSet_14071CA30* unknown_fields); // 0x0000000140A6C870
// iblis: differs the skip result is tested here, so it is declared to return bool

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
    return (int)(input->pEnd - input->pCur);
}

static inline void Advance(CodedInputStream* input, int amount)
{
    input->pCur += amount;
}

static inline bool ReadVarint64(CodedInputStream* input, unsigned long long* value)
{
    if (input->pCur < input->pEnd && *input->pCur < 0x80)
    {
        *value = *input->pCur;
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

static inline bool ReadVarint32SlowInto(CodedInputStream* input, uint32* value, unsigned long long* result)
{
    if (!sub_0000000140A6B230(input, result))
        return false;
    *value = (uint32)*result;
    return true;
}

static inline bool ReadVarint32Fallback(CodedInputStream* input, uint32* value)
{
    // LTCG inlined this from coded_stream.cc after the caller was optimised: the result comes back through a
    // temporary, so the caller keeps its own copy in a register (not original form)
    unsigned long long temp;
    if (BufferSize(input) >= 10 ||
        (input->pEnd > input->pCur && !(input->pEnd[-1] & 0x80)))
    {
        const uint8* end = ReadVarint32FromArray(input->pCur, &temp);
        if (end == nullptr)
            return false;
        *value = (uint32)temp;
        input->pCur = end;
        return true;
    }
    else
    {
        uint32 temp32;
        bool result = ReadVarint32SlowInto(input, &temp32, &temp);
        *value = temp32;
        return result;
    }
}

static inline bool ReadVarint32(CodedInputStream* input, uint32* value)
{
    if (input->pCur < input->pEnd && *input->pCur < 0x80)
    {
        *value = *input->pCur;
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
    if (input->pCur < input->pEnd)
    {
        if (static_cast<int8>(input->pCur[0]) > 0)
        {
            const uint32 kMax1ByteVarint = 0x7f;
            uint32 tag = input->nLastTag = input->pCur[0];
            Advance(input, 1);
            return MakePair_14071CA30(tag, cutoff >= kMax1ByteVarint || tag <= cutoff);
        }
    }
    input->nLastTag = sub_0000000140A6B080(input);
    return MakePair_14071CA30(input->nLastTag, static_cast<uint32>(input->nLastTag - 1) < cutoff);
}

static inline bool ExpectTag(CodedInputStream* input, uint32 expected)
{
    if (input->pCur < input->pEnd && input->pCur[0] == expected)
    {
        Advance(input, 1);
        return true;
    }
    return false;
}

static inline bool ExpectAtEnd(CodedInputStream* input)
{
    if (input->pCur == input->pEnd &&
        ((input->nBufferSizeAfterLimit != 0) || (input->nTotalBytesRead == input->nCurrentLimit)))
    {
        input->nLastTag = 0;
        input->bLegitimateEnd = true;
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
    return input->bLegitimateEnd;
}

static inline void RecomputeBufferLimits(CodedInputStream* input)
{
    input->pEnd += input->nBufferSizeAfterLimit;
    int closest_limit = Min_14071CA30(input->nCurrentLimit, input->total_bytes_limit_);
    if (closest_limit < input->nTotalBytesRead)
    {
        input->nBufferSizeAfterLimit = input->nTotalBytesRead - closest_limit;
        input->pEnd -= input->nBufferSizeAfterLimit;
    }
    else
    {
        input->nBufferSizeAfterLimit = 0;
    }
}

static inline void PopLimit(CodedInputStream* input, int limit)
{
    input->nCurrentLimit = limit;
    RecomputeBufferLimits(input);
    input->bLegitimateEnd = false;
}

static inline int GetTagFieldNumber(uint32 tag)
{
    return static_cast<int>(tag >> 3);
}

static inline int GetTagWireType(uint32 tag)
{
    return static_cast<int>(tag & 7);
}

static inline bool MergePartialFromCodedStream(Message_14118E940* value, CodedInputStream* input)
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
            if (tag == 9)
            {
                if (!sub_0000000140A6C3F0(input, &value->x_))
                    return false;
                value->_has_bits_[0] |= 0x1u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 17))
                goto parse_y;
            break;
        }
        case 2:
        {
            if (tag == 17)
            {
            parse_y:
                if (!sub_0000000140A6C3F0(input, &value->y_))
                    return false;
                value->_has_bits_[0] |= 0x2u;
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

// 0x000000014118E940
bool sub_000000014118E940(CodedInputStream* input, Message_14118E940* value)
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
