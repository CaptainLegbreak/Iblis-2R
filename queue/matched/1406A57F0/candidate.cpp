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

struct Message_1406A3D20;
struct Message_1406A36C0;
struct Owner_1406A36C0;
Message_1406A36C0* sub_00000001406A36C0(Owner_1406A36C0* pThis);   // 0x00000001406A36C0
bool MergePartialFromCodedStream(Message_1406A36C0* pThis, CodedInput_1411A7D50* pInput);   // 0x00000001406A4BD0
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
static inline bool ReadMessage_1406A4BD0(CodedInputStream* input, Message_1406A36C0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_00000001409F1180(input, length);
    if (!MergePartialFromCodedStream(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
struct Message_1406A3780;
struct Owner_1406A3780;
struct Message_1406D9250;
Message_1406A3780* sub_00000001406A3780(Owner_1406A3780* pThis);   // 0x00000001406A3780
bool sub_00000001406A33C0(CodedInput_1411A7D50* input, Message_1406D9250* value);   // 0x00000001406A33C0
struct Message_1406A3840;
struct Owner_1406A3840;
struct Message_1406E0300;
Message_1406A3840* sub_00000001406A3840(Owner_1406A3840* pThis);   // 0x00000001406A3840
bool sub_00000001406A7100(CodedInput_1411A7D50* input, Message_1406E0300* value);   // 0x00000001406A7100
struct Message_1406A38F0;
struct Owner_1406A38F0;
struct Message_1406E6870;
Message_1406A38F0* sub_00000001406A38F0(Owner_1406A38F0* pThis);   // 0x00000001406A38F0
bool sub_00000001406A7220(CodedInput_1411A7D50* input, Message_1406E6870* value);   // 0x00000001406A7220
struct Sub_1406A39B0;
struct Message_1406A39B0;
struct Message_1406A7340;
Sub_1406A39B0* sub_00000001406A39B0(Message_1406A39B0* pThis);   // 0x00000001406A39B0
bool sub_00000001406A7340(CodedInput_1411A7D50* input, Message_1406A7340* value);   // 0x00000001406A7340
struct Object_1406A3A40;
struct Owner_1406A3A40;
struct Message_1406E5740;
Object_1406A3A40* sub_00000001406A3A40(Owner_1406A3A40* pThis);   // 0x00000001406A3A40
bool sub_00000001406A7530(CodedInput_1411A7D50* input, Message_1406E5740* value);   // 0x00000001406A7530
struct sub_00000001406DA4C0_Msg;
struct Owner_1406A3AD0;
struct Message_1406DA740;
sub_00000001406DA4C0_Msg* sub_00000001406A3AD0(Owner_1406A3AD0* pThis);   // 0x00000001406A3AD0
bool sub_00000001406A7650(CodedInput_1411A7D50* input, Message_1406DA740* value);   // 0x00000001406A7650
struct Data_1406A3B40;
struct Owner_1406A3B40;
struct Message_1406E1540;
Data_1406A3B40* sub_00000001406A3B40(Owner_1406A3B40* pThis);   // 0x00000001406A3B40
bool sub_00000001406A7770(CodedInput_1411A7D50* input, Message_1406E1540* value);   // 0x00000001406A7770
struct Child_1406A3BE0;
struct Message_1406A3BE0;
struct Message_1406E7910;
Child_1406A3BE0* sub_00000001406A3BE0(Message_1406A3BE0* pThis);   // 0x00000001406A3BE0
bool sub_00000001406A7890(CodedInput_1411A7D50* input, Message_1406E7910* value);   // 0x00000001406A7890
struct Message_1406A3C70;
struct Owner_1406A3C70;
struct Message_1406A79B0;
Message_1406A3C70* sub_00000001406A3C70(Owner_1406A3C70* pThis);   // 0x00000001406A3C70
bool sub_00000001406A79B0(CodedInput_1411A7D50* input, Message_1406A79B0* value);   // 0x00000001406A79B0
struct Child_1406A3D20;
struct Message_1406DDA00;
bool sub_00000001406A7C10(CodedInput_1411A7D50* input, Message_1406DDA00* value);   // 0x00000001406A7C10
struct Sub_1406A57F0_12;
struct Message_1406E37C0;
void* sub_00000001406A3DE0(void* pOwner);   // 0x00000001406A3DE0
bool sub_00000001406A7D30(CodedInput_1411A7D50* input, Message_1406E37C0* value);   // 0x00000001406A7D30
struct Object_1406A3EB0;
struct Owner_1406A3EB0;
struct Message_1406E2780;
Object_1406A3EB0* sub_00000001406A3EB0(Owner_1406A3EB0* pThis);   // 0x00000001406A3EB0
bool sub_00000001406A7E50(CodedInput_1411A7D50* input, Message_1406E2780* value);   // 0x00000001406A7E50

// A generated protobuf message (2.x).
struct Message_1406A3D20
{
    Child_1406A3D20* MutableChild();   // 0x00000001406A3D20
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    Message_1406A36C0* pField1;
    Message_1406A3780* pField2;
    Message_1406A3840* pField3;
    Message_1406A38F0* pField4;
    Sub_1406A39B0* pField5;
    Object_1406A3A40* pField6;
    sub_00000001406DA4C0_Msg* pField7;
    Data_1406A3B40* pField8;
    Child_1406A3BE0* pField9;
    Message_1406A3C70* pField10;
    Child_1406A3D20* pField11;
    Sub_1406A57F0_12* pField12;
    Object_1406A3EB0* pField13;

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x00000001406A57F0
bool Message_1406A3D20::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(ReadMessage_1406A4BD0(input, sub_00000001406A36C0(reinterpret_cast<Owner_1406A36C0*>(this))));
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
                DO_(sub_00000001406A33C0(input, reinterpret_cast<Message_1406D9250*>(sub_00000001406A3780(reinterpret_cast<Owner_1406A3780*>(this)))));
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
                DO_(sub_00000001406A7100(input, reinterpret_cast<Message_1406E0300*>(sub_00000001406A3840(reinterpret_cast<Owner_1406A3840*>(this)))));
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
                DO_(sub_00000001406A7220(input, reinterpret_cast<Message_1406E6870*>(sub_00000001406A38F0(reinterpret_cast<Owner_1406A38F0*>(this)))));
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
                DO_(sub_00000001406A7340(input, reinterpret_cast<Message_1406A7340*>(sub_00000001406A39B0(reinterpret_cast<Message_1406A39B0*>(this)))));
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
                DO_(sub_00000001406A7530(input, reinterpret_cast<Message_1406E5740*>(sub_00000001406A3A40(reinterpret_cast<Owner_1406A3A40*>(this)))));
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
                DO_(sub_00000001406A7650(input, reinterpret_cast<Message_1406DA740*>(sub_00000001406A3AD0(reinterpret_cast<Owner_1406A3AD0*>(this)))));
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
                DO_(sub_00000001406A7770(input, reinterpret_cast<Message_1406E1540*>(sub_00000001406A3B40(reinterpret_cast<Owner_1406A3B40*>(this)))));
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
                DO_(sub_00000001406A7890(input, reinterpret_cast<Message_1406E7910*>(sub_00000001406A3BE0(reinterpret_cast<Message_1406A3BE0*>(this)))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 82)) goto parse_f10;
            break;
        }
        case 10:
        {
            if (tag == 82)
            {
            parse_f10:
                DO_(sub_00000001406A79B0(input, reinterpret_cast<Message_1406A79B0*>(sub_00000001406A3C70(reinterpret_cast<Owner_1406A3C70*>(this)))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 90)) goto parse_f11;
            break;
        }
        case 11:
        {
            if (tag == 90)
            {
            parse_f11:
                DO_(sub_00000001406A7C10(input, reinterpret_cast<Message_1406DDA00*>(this->MutableChild())));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 98)) goto parse_f12;
            break;
        }
        case 12:
        {
            if (tag == 98)
            {
            parse_f12:
                DO_(sub_00000001406A7D30(input, reinterpret_cast<Message_1406E37C0*>(((Sub_1406A57F0_12*)sub_00000001406A3DE0((void*)this)))));
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 106)) goto parse_f13;
            break;
        }
        case 13:
        {
            if (tag == 106)
            {
            parse_f13:
                DO_(sub_00000001406A7E50(input, reinterpret_cast<Message_1406E2780*>(sub_00000001406A3EB0(reinterpret_cast<Owner_1406A3EB0*>(this)))));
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

