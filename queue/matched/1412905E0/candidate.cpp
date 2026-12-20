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

typedef CodedInput_14122C5C0 CodedInputStream;

const uint8* sub_0000000140A6AFF0(const uint8* buffer, unsigned long long* value);                   // 0x0000000140A6AFF0
bool sub_0000000140A6B230(void* input, unsigned long long* value);                        // 0x0000000140A6B230
int sub_0000000140A6AE90(CodedInputStream* input, int byte_limit);                        // 0x0000000140A6AE90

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
    // LTCG inlined this after the caller was optimised: the result comes back through a
    // temporary, so the caller keeps its own copy in a register (not original form)
    unsigned long long temp;
    if (BufferSize(input) >= 10 ||
        (input->pEnd > input->pCur && !(input->pEnd[-1] & 0x80)))
    {
        const uint8* end = sub_0000000140A6AFF0(input->pCur, &temp);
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

unsigned int sub_0000000140A6B080(CodedInput_14122C5C0* pInput);   // 0x0000000140A6B080
bool sub_0000000140A6C870(void* p1, unsigned int n2, void* p3);   // 0x0000000140A6C870
// iblis: differs WireFormat::SkipField returns bool; the caller tests it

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

static inline bool ExpectAtEnd(CodedInputStream* input)
{
    if (input->pCur == input->pEnd &&
        ((input->nBufferSizeAfterLimit != 0) ||
         (input->nTotalBytesRead == input->nCurrentLimit)))
    {
        input->nLastTag = 0;
        input->bLegitimateEnd = true;
        return true;
    }
    return false;
}

static inline int GetTagFieldNumber(uint32 tag)
{
    return static_cast<int>(tag >> 3);
}

static inline int GetTagWireType(uint32 tag)
{
    return static_cast<int>(tag & 7);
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

struct Message_1412905E0;
struct Sub_1412905E0_1;
struct Message_1412920C0;
Sub_1412905E0_1* sub_000000014128D160(Message_1412905E0* pThis);   // 0x000000014128D160
bool sub_0000000141294BA0(CodedInput_14122C5C0* input, Message_1412920C0* value);   // 0x0000000141294BA0
struct Sub_1412905E0_2;
Sub_1412905E0_2* sub_000000014128D250(Message_1412905E0* pThis);   // 0x000000014128D250
bool sub_0000000141294CC0(CodedInput_14122C5C0* input, Sub_1412905E0_2* value);   // 0x0000000141294CC0
struct Sub_1412905E0_3;
Sub_1412905E0_3* sub_000000014128D340(Message_1412905E0* pThis);   // 0x000000014128D340
bool sub_0000000141294F00(CodedInput_14122C5C0* input, Sub_1412905E0_3* value);   // 0x0000000141294F00
struct Sub_1412905E0_4;
struct Message_141293970;
Sub_1412905E0_4* sub_000000014128D430(Message_1412905E0* pThis);   // 0x000000014128D430
bool sub_0000000141295140(CodedInput_14122C5C0* input, Message_141293970* value);   // 0x0000000141295140
struct Sub_1412905E0_5;
Sub_1412905E0_5* sub_000000014128D540(Message_1412905E0* pThis);   // 0x000000014128D540
bool sub_0000000141291460(Sub_1412905E0_5* pThis, CodedInput_14122C5C0* pInput);   // 0x0000000141291460
const uint8* sub_0000000140A6AFF0(const uint8* buffer, uint32* value);   // 0x0000000140A6AFF0
// iblis: differs ReadVarint32FromArray, declared here with the uint32 result it has in protobuf's source
static inline bool ReadVarint32SlowClean(CodedInputStream* input, uint32* value)
{
    unsigned long long result;
    if (!sub_0000000140A6B230(input, &result))
        return false;
    *value = (uint32)result;
    return true;
}
static inline bool ReadVarint32FallbackClean(CodedInputStream* input, uint32* value)
{
    if (BufferSize(input) >= 10 || (input->pEnd > input->pCur && !(input->pEnd[-1] & 0x80)))
    {
        const uint8* end = sub_0000000140A6AFF0(input->pCur, value);
        if (end == nullptr)
            return false;
        input->pCur = end;
        return true;
    }
    else
    {
        return ReadVarint32SlowClean(input, value);
    }
}
static inline bool ReadVarint32Clean(CodedInputStream* input, uint32* value)
{
    if (input->pCur < input->pEnd && *input->pCur < 0x80)
    {
        *value = *input->pCur;
        Advance(input, 1);
        return true;
    }
    else
    {
        return ReadVarint32FallbackClean(input, value);
    }
}
static inline bool ReadMessage_141291460(CodedInputStream* input, Sub_1412905E0_5* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!sub_0000000141291460(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Sub_1412905E0_6;
struct Message_141243AC0;
Sub_1412905E0_6* sub_000000014128D630(Message_1412905E0* pThis);   // 0x000000014128D630
bool sub_0000000141243AC0(CodedInput_14122C5C0* input, Message_141243AC0* value);   // 0x0000000141243AC0
struct Sub_1412905E0_7;
struct Message_141293F90;
Sub_1412905E0_7* sub_000000014128D720(Message_1412905E0* pThis);   // 0x000000014128D720
bool sub_0000000141295260(CodedInput_14122C5C0* input, Message_141293F90* value);   // 0x0000000141295260
struct Sub_1412905E0_8;
Sub_1412905E0_8* sub_000000014128D810(Message_1412905E0* pThis);   // 0x000000014128D810

// A generated protobuf message (2.x).
struct Message_1412905E0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    Sub_1412905E0_1* pField1;
    Sub_1412905E0_2* pField2;
    Sub_1412905E0_3* pField3;
    Sub_1412905E0_4* pField4;
    Sub_1412905E0_5* pField5;
    Sub_1412905E0_6* pField6;
    Sub_1412905E0_7* pField7;
    Sub_1412905E0_8* pField8;

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x00000001412905E0
bool Message_1412905E0::MergePartialFromCodedStream(CodedInputStream* input)
{
    uint32 tag;
    for (;;)
    {
        Pair_14071CA30<uint32, bool> p = ReadTagWithCutoff(input, 127);
        tag = p.first;
        if (!p.second) goto handle_unusual;
        switch (GetTagFieldNumber(tag))
        {
        case 1:
        {
            if (tag == 10)
            {
                DO_(sub_0000000141294BA0(input, reinterpret_cast<Message_1412920C0*>(sub_000000014128D160(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 18)) goto parse_f2;
            break;
        }
        case 2:
        {
            if (tag == 18)
            {
            parse_f2:
                DO_(sub_0000000141294CC0(input, sub_000000014128D250(this)));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 26)) goto parse_f3;
            break;
        }
        case 3:
        {
            if (tag == 26)
            {
            parse_f3:
                DO_(sub_0000000141294F00(input, sub_000000014128D340(this)));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 34)) goto parse_f4;
            break;
        }
        case 4:
        {
            if (tag == 34)
            {
            parse_f4:
                DO_(sub_0000000141295140(input, reinterpret_cast<Message_141293970*>(sub_000000014128D430(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 42)) goto parse_f5;
            break;
        }
        case 5:
        {
            if (tag == 42)
            {
            parse_f5:
                DO_(ReadMessage_141291460(input, sub_000000014128D540(this)));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 50)) goto parse_f6;
            break;
        }
        case 6:
        {
            if (tag == 50)
            {
            parse_f6:
                DO_(sub_0000000141243AC0(input, reinterpret_cast<Message_141243AC0*>(sub_000000014128D630(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 58)) goto parse_f7;
            break;
        }
        case 7:
        {
            if (tag == 58)
            {
            parse_f7:
                DO_(sub_0000000141295260(input, reinterpret_cast<Message_141293F90*>(sub_000000014128D720(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 66)) goto parse_f8;
            break;
        }
        case 8:
        {
            if (tag == 66)
            {
            parse_f8:
                DO_(sub_0000000141295140(input, reinterpret_cast<Message_141293970*>(sub_000000014128D810(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectAtEnd(input)) goto success;
            break;
        }
        default:
        {
        handle_unusual:
            if (tag == 0 || GetTagWireType(tag) == 4)
                goto success;
            DO_(sub_0000000140A6C870(input, tag, &pUnknownFields));
            break;
        }
        }
    }
success:
    return true;
failure:
    return false;
}
#undef DO_

