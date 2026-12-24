typedef unsigned char uint8;
typedef signed char int8;
typedef unsigned int uint32;

struct CodedInput_1411A7D50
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

typedef CodedInput_1411A7D50 CodedInputStream;

const uint8* ReadVarint32FromArray(const uint8* buffer, unsigned long long* value);                   // 0x00000001409F12E0
bool sub_00000001409F1520(void* input, unsigned long long* value);                        // 0x00000001409F1520
int sub_00000001409F1180(CodedInputStream* input, int byte_limit);                        // 0x00000001409F1180

// std::pair, std::make_pair and std::min as the STL has them (units here take no STL headers)
template <class T1, class T2>
struct Pair_1406ACD30
{
    T1 first;
    T2 second;
    Pair_1406ACD30(const T1& a, const T2& b) : first(a), second(b) {}
};

template <class T1, class T2>
inline Pair_1406ACD30<T1, T2> MakePair_1406ACD30(T1 a, T2 b)
{
    return Pair_1406ACD30<T1, T2>(a, b);
}

template <class T>
inline const T& Min_1406ACD30(const T& a, const T& b)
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
        return sub_00000001409F1520(input, value);
    }
}

static inline bool ReadVarint32Slow(CodedInputStream* input, uint32* value)
{
    unsigned long long result;
    if (!sub_00000001409F1520(input, &result))
        return false;
    *value = (uint32)result;
    return true;
}

static inline bool ReadVarint32SlowInto(CodedInputStream* input, uint32* value, unsigned long long* result)
{
    if (!sub_00000001409F1520(input, result))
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
    int closest_limit = Min_1406ACD30(input->nCurrentLimit, input->total_bytes_limit_);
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

unsigned int sub_00000001409F1370(CodedInput_1411A7D50* pInput);   // 0x00000001409F1370
bool sub_00000001409F2B60(void* p1, unsigned int n2, void* p3);   // 0x00000001409F2B60
// iblis: differs WireFormat::SkipField returns bool; the caller tests it

static inline Pair_1406ACD30<uint32, bool> ReadTagWithCutoff(CodedInputStream* input, uint32 cutoff)
{
    if (input->pCur < input->pEnd)
    {
        if (static_cast<int8>(input->pCur[0]) > 0)
        {
            const uint32 kMax1ByteVarint = 0x7f;
            uint32 tag = input->nLastTag = input->pCur[0];
            Advance(input, 1);
            return MakePair_1406ACD30(tag, cutoff >= kMax1ByteVarint || tag <= cutoff);
        }
    }
    input->nLastTag = sub_00000001409F1370(input);
    return MakePair_1406ACD30(input->nLastTag, static_cast<uint32>(input->nLastTag - 1) < cutoff);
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

struct Message_140CE5F60;
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
struct Message_1406D9250;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
bool sub_00000001406A33C0(CodedInput_1411A7D50* input, Message_1406D9250* value);   // 0x00000001406A33C0
struct Helper_0000000140CE50A0;
struct Owner_0000000140CE50A0;
Helper_0000000140CE50A0* sub_0000000140CE50A0(Owner_0000000140CE50A0* pThis);   // 0x0000000140CE50A0
namespace google { namespace protobuf { namespace io { class CodedInputStream; } } }
struct Object_1406B63B0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001406B6500
};
const uint8* ReadVarint32FromArray(const uint8* buffer, uint32* value);   // 0x00000001409F12E0
// iblis: differs ReadVarint32FromArray, declared here with the uint32 result it has in protobuf's source
static inline bool ReadVarint32SlowClean(CodedInputStream* input, uint32* value)
{
    unsigned long long result;
    if (!sub_00000001409F1520(input, &result))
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
static inline bool ReadMessage_1406B6500(CodedInputStream* input, Object_1406B63B0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_00000001409F1180(input, length);
    if (!value->MergePartialFromCodedStream(reinterpret_cast<::google::protobuf::io::CodedInputStream*>(input)))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Message_1406B5A00;
struct Message_1406E8930;
struct RepeatedPtrField_1406B5A00
{
    void* aWords[3];
};
Message_1406B5A00* sub_00000001406B5A00(RepeatedPtrField_1406B5A00* pField);   // 0x00000001406B5A00
bool sub_00000001406B4A90(CodedInput_1411A7D50* input, Message_1406E8930* value);   // 0x00000001406B4A90
struct SubMessage_1406B1F60;
struct Message_1406B1F60;
struct Message_1406EC9F0;
SubMessage_1406B1F60* sub_00000001406B1F60(Message_1406B1F60* pThis);   // 0x00000001406B1F60
bool sub_00000001406B4BB0(CodedInput_1411A7D50* input, Message_1406EC9F0* value);   // 0x00000001406B4BB0
struct SubMessage_1406B2000;
struct Message_1406B2000;
struct Message_1406EA4E0;
SubMessage_1406B2000* sub_00000001406B2000(Message_1406B2000* pThis);   // 0x00000001406B2000
bool sub_00000001406B4CD0(CodedInput_1411A7D50* input, Message_1406EA4E0* value);   // 0x00000001406B4CD0
struct Message_1406B20A0;
struct Owner_1406B20A0;
struct Message_1406CDCF0;
Message_1406B20A0* sub_00000001406B20A0(Owner_1406B20A0* pThis);   // 0x00000001406B20A0
bool sub_00000001406B4DF0(CodedInput_1411A7D50* input, Message_1406CDCF0* value);   // 0x00000001406B4DF0
struct sub_00000001406CF9D0_Msg;
struct Message_1406B2160;
struct Message_1406CFE60;
sub_00000001406CF9D0_Msg* sub_00000001406B2160(Message_1406B2160* pThis);   // 0x00000001406B2160
bool sub_00000001406B4F10(CodedInput_1411A7D50* input, Message_1406CFE60* value);   // 0x00000001406B4F10

// A generated protobuf message (2.x).
struct Message_140CE5F60
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    Message_1406A8DE0* pField1;   // 0x18
    Helper_0000000140CE50A0* pField2;   // 0x20
    RepeatedPtrField_1406B5A00 tField3;   // 0x28
    SubMessage_1406B1F60* pField4;   // 0x40
    SubMessage_1406B2000* pField5;   // 0x48
    Message_1406B20A0* pField6;   // 0x50
    sub_00000001406CF9D0_Msg* pField7;   // 0x58

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000140CE5F60
bool Message_140CE5F60::MergePartialFromCodedStream(CodedInputStream* input)
{
    uint32 tag;
    for (;;)
    {
        Pair_1406ACD30<uint32, bool> p = ReadTagWithCutoff(input, 127);
        tag = p.first;
        if (!p.second) goto handle_unusual;
        switch (GetTagFieldNumber(tag))
        {
        case 1:
        {
            if (tag == 10)
            {
                DO_(sub_00000001406A33C0(input, reinterpret_cast<Message_1406D9250*>(sub_00000001406A8DE0(reinterpret_cast<Owner_1406A8DE0*>(this)))));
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
                DO_(ReadMessage_1406B6500(input, reinterpret_cast<Object_1406B63B0*>(sub_0000000140CE50A0(reinterpret_cast<Owner_0000000140CE50A0*>(this)))));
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
                DO_(sub_00000001406B4A90(input, reinterpret_cast<Message_1406E8930*>(sub_00000001406B5A00(&tField3))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 26)) goto parse_f3;
            if (ExpectTag(input, 34)) goto parse_f4;
            break;
        }
        case 4:
        {
            if (tag == 34)
            {
            parse_f4:
                DO_(sub_00000001406B4BB0(input, reinterpret_cast<Message_1406EC9F0*>(sub_00000001406B1F60(reinterpret_cast<Message_1406B1F60*>(this)))));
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
                DO_(sub_00000001406B4CD0(input, reinterpret_cast<Message_1406EA4E0*>(sub_00000001406B2000(reinterpret_cast<Message_1406B2000*>(this)))));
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
                DO_(sub_00000001406B4DF0(input, reinterpret_cast<Message_1406CDCF0*>(sub_00000001406B20A0(reinterpret_cast<Owner_1406B20A0*>(this)))));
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
                DO_(sub_00000001406B4F10(input, reinterpret_cast<Message_1406CFE60*>(sub_00000001406B2160(reinterpret_cast<Message_1406B2160*>(this)))));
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
            DO_(sub_00000001409F2B60(input, tag, &pUnknownFields));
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

