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

struct Message_141185F80;
void* sub_000000014117C650(void* pThis);   // 0x000000014117C650
bool sub_000000014117CC00(void* pThis, CodedInput_14122C5C0* pInput);   // 0x000000014117CC00
const uint8* ReadVarint32FromArray(const uint8* buffer, uint32* value);   // 0x0000000140A6AFF0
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
        const uint8* end = ReadVarint32FromArray(input->pCur, value);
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
static inline bool ReadMessage_14117CC00(CodedInputStream* input, void* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!sub_000000014117CC00(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Sub_141185F80_2;
Sub_141185F80_2* sub_0000000141170B30(Message_141185F80* pThis);   // 0x0000000141170B30
namespace google { namespace protobuf { namespace io { class CodedInputStream; } } }
struct Object_14117EBA0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014117ED10
};
static inline bool ReadMessage_14117ED10(CodedInputStream* input, Object_14117EBA0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!value->MergePartialFromCodedStream(reinterpret_cast<::google::protobuf::io::CodedInputStream*>(input)))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Message_141170BC0;
struct Owner_141170BC0;
Message_141170BC0* sub_0000000141170BC0(Owner_141170BC0* pThis);   // 0x0000000141170BC0
bool sub_000000014117F6F0(Message_141170BC0* pThis, CodedInput_14122C5C0* pInput);   // 0x000000014117F6F0
static inline bool ReadMessage_14117F6F0(CodedInputStream* input, Message_141170BC0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!sub_000000014117F6F0(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Message_141191B80;
struct Message_141180AF0;
struct RepeatedPtrField_141191B80
{
    void* aWords[3];
};
Message_141191B80* sub_0000000141191B80(RepeatedPtrField_141191B80* pField);   // 0x0000000141191B80
bool sub_00000001411907F0(CodedInput_14122C5C0* input, Message_141180AF0* value);   // 0x00000001411907F0
struct Message_141191C70;
struct Message_1411825F0;
struct RepeatedPtrField_141191C70
{
    void* aWords[3];
};
Message_141191C70* sub_0000000141191C70(RepeatedPtrField_141191C70* pField);   // 0x0000000141191C70
bool sub_0000000141190910(CodedInput_14122C5C0* input, Message_1411825F0* value);   // 0x0000000141190910
struct Message_141191D20;
struct Message_141190A30;
struct RepeatedPtrField_141191D20
{
    void* aWords[3];
};
Message_141191D20* sub_0000000141191D20(RepeatedPtrField_141191D20* pField);   // 0x0000000141191D20
bool sub_0000000141190A30(CodedInput_14122C5C0* input, Message_141190A30* value);   // 0x0000000141190A30
struct Sub_141185F80_8;
Sub_141185F80_8* sub_0000000141170C80(Message_141185F80* pThis);   // 0x0000000141170C80
struct Object_14117A9E0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014117AB40
};
static inline bool ReadMessage_14117AB40(CodedInputStream* input, Object_14117A9E0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!value->MergePartialFromCodedStream(reinterpret_cast<::google::protobuf::io::CodedInputStream*>(input)))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Message_141170D10;
struct Owner_141170D10;
Message_141170D10* sub_0000000141170D10(Owner_141170D10* pThis);   // 0x0000000141170D10
bool sub_0000000141180360(Message_141170D10* pThis, CodedInput_14122C5C0* pInput);   // 0x0000000141180360
static inline bool ReadMessage_141180360(CodedInputStream* input, Message_141170D10* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_0000000140A6AE90(input, length);
    if (!sub_0000000141180360(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}

// A generated protobuf message (2.x).
struct Message_141185F80
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    void* pField1;   // 0x18
    Sub_141185F80_2* pField2;   // 0x20
    Message_141170BC0* pField3;   // 0x28
    RepeatedPtrField_141191B80 tField5;   // 0x30
    RepeatedPtrField_141191C70 tField6;   // 0x48
    RepeatedPtrField_141191D20 tField7;   // 0x60
    Sub_141185F80_8* pField8;   // 0x78
    Message_141170D10* pField9;   // 0x80

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000141185F80
bool Message_141185F80::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(ReadMessage_14117CC00(input, sub_000000014117C650(reinterpret_cast<void*>(this))));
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
                DO_(ReadMessage_14117ED10(input, reinterpret_cast<Object_14117EBA0*>(sub_0000000141170B30(this))));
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
                DO_(ReadMessage_14117F6F0(input, sub_0000000141170BC0(reinterpret_cast<Owner_141170BC0*>(this))));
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
                DO_(sub_00000001411907F0(input, reinterpret_cast<Message_141180AF0*>(sub_0000000141191B80(&tField5))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 42)) goto parse_f5;
            if (ExpectTag(input, 50)) goto parse_f6;
            break;
        }
        case 6:
        {
            if (tag == 50)
            {
            parse_f6:
                DO_(sub_0000000141190910(input, reinterpret_cast<Message_1411825F0*>(sub_0000000141191C70(&tField6))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 50)) goto parse_f6;
            if (ExpectTag(input, 58)) goto parse_f7;
            break;
        }
        case 7:
        {
            if (tag == 58)
            {
            parse_f7:
                DO_(sub_0000000141190A30(input, reinterpret_cast<Message_141190A30*>(sub_0000000141191D20(&tField7))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 58)) goto parse_f7;
            if (ExpectTag(input, 66)) goto parse_f8;
            break;
        }
        case 8:
        {
            if (tag == 66)
            {
            parse_f8:
                DO_(ReadMessage_14117AB40(input, reinterpret_cast<Object_14117A9E0*>(sub_0000000141170C80(this))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 74)) goto parse_f9;
            break;
        }
        case 9:
        {
            if (tag == 74)
            {
            parse_f9:
                DO_(ReadMessage_141180360(input, sub_0000000141170D10(reinterpret_cast<Owner_141170D10*>(this))));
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

