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

const uint8* ReadVarint32FromArray(const uint8* buffer, unsigned long long* value);                   // 0x0000000140A6AFF0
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

struct Message_141236D50;
static inline bool ReadBool(CodedInputStream* input, bool* value)
{
    unsigned long long temp;
    if (!ReadVarint64(input, &temp))
        return false;
    *value = temp != 0;
    return true;
}

// A generated protobuf message (2.x).
struct Message_141236D50
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    bool bField1;   // 0x18
    bool bField2;   // 0x19
    bool bField3;   // 0x1A
    bool bField4;   // 0x1B
    bool bField5;   // 0x1C
    bool bField6;   // 0x1D
    bool bField7;   // 0x1E
    bool bField8;   // 0x1F
    bool bField9;   // 0x20
    bool bField10;   // 0x21
    bool bField11;   // 0x22
    bool bField12;   // 0x23
    bool bField13;   // 0x24
    bool bField14;   // 0x25
    bool bField15;   // 0x26

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000141236D50
bool Message_141236D50::MergePartialFromCodedStream(CodedInputStream* input)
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
            if (tag == 8)
            {
                DO_(ReadBool(input, &bField1));
                aHasBits[0] |= 0x00000001u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 16)) goto parse_f2;
            break;
        }
        case 2:
        {
            if (tag == 16)
            {
            parse_f2:
                DO_(ReadBool(input, &bField2));
                aHasBits[0] |= 0x00000002u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 24)) goto parse_f3;
            break;
        }
        case 3:
        {
            if (tag == 24)
            {
            parse_f3:
                DO_(ReadBool(input, &bField3));
                aHasBits[0] |= 0x00000004u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 32)) goto parse_f4;
            break;
        }
        case 4:
        {
            if (tag == 32)
            {
            parse_f4:
                DO_(ReadBool(input, &bField4));
                aHasBits[0] |= 0x00000008u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 40)) goto parse_f5;
            break;
        }
        case 5:
        {
            if (tag == 40)
            {
            parse_f5:
                DO_(ReadBool(input, &bField5));
                aHasBits[0] |= 0x00000010u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 48)) goto parse_f6;
            break;
        }
        case 6:
        {
            if (tag == 48)
            {
            parse_f6:
                DO_(ReadBool(input, &bField6));
                aHasBits[0] |= 0x00000020u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 56)) goto parse_f7;
            break;
        }
        case 7:
        {
            if (tag == 56)
            {
            parse_f7:
                DO_(ReadBool(input, &bField7));
                aHasBits[0] |= 0x00000040u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 64)) goto parse_f8;
            break;
        }
        case 8:
        {
            if (tag == 64)
            {
            parse_f8:
                DO_(ReadBool(input, &bField8));
                aHasBits[0] |= 0x00000080u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 72)) goto parse_f9;
            break;
        }
        case 9:
        {
            if (tag == 72)
            {
            parse_f9:
                DO_(ReadBool(input, &bField9));
                aHasBits[0] |= 0x00000100u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 80)) goto parse_f10;
            break;
        }
        case 10:
        {
            if (tag == 80)
            {
            parse_f10:
                DO_(ReadBool(input, &bField10));
                aHasBits[0] |= 0x00000200u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 88)) goto parse_f11;
            break;
        }
        case 11:
        {
            if (tag == 88)
            {
            parse_f11:
                DO_(ReadBool(input, &bField11));
                aHasBits[0] |= 0x00000400u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 96)) goto parse_f12;
            break;
        }
        case 12:
        {
            if (tag == 96)
            {
            parse_f12:
                DO_(ReadBool(input, &bField12));
                aHasBits[0] |= 0x00000800u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 104)) goto parse_f13;
            break;
        }
        case 13:
        {
            if (tag == 104)
            {
            parse_f13:
                DO_(ReadBool(input, &bField13));
                aHasBits[0] |= 0x00001000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 112)) goto parse_f14;
            break;
        }
        case 14:
        {
            if (tag == 112)
            {
            parse_f14:
                DO_(ReadBool(input, &bField14));
                aHasBits[0] |= 0x00002000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 120)) goto parse_f15;
            break;
        }
        case 15:
        {
            if (tag == 120)
            {
            parse_f15:
                DO_(ReadBool(input, &bField15));
                aHasBits[0] |= 0x00004000u;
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

