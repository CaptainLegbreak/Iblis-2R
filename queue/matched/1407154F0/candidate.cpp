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

struct Message_1407154F0;
struct Message_1407133C0;
struct Owner_1407133C0;
Message_1407133C0* sub_00000001407133C0(Owner_1407133C0* pThis);   // 0x00000001407133C0
bool MergePartialFromCodedStream(Message_1407133C0* pThis, CodedInput_14122C5C0* pInput);   // 0x00000001407148D0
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
static inline bool ReadMessage_1407148D0(CodedInputStream* input, Message_1407133C0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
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
struct Message_140713480;
struct Owner_140713480;
struct Message_140748F50;
Message_140713480* sub_0000000140713480(Owner_140713480* pThis);   // 0x0000000140713480
bool sub_00000001407130C0(CodedInput_14122C5C0* input, Message_140748F50* value);   // 0x00000001407130C0
struct Message_140713540;
struct Owner_140713540;
struct Message_140750000;
Message_140713540* sub_0000000140713540(Owner_140713540* pThis);   // 0x0000000140713540
bool sub_0000000140716E00(CodedInput_14122C5C0* input, Message_140750000* value);   // 0x0000000140716E00
struct Message_1407135F0;
struct Owner_1407135F0;
struct Message_140756570;
Message_1407135F0* sub_00000001407135F0(Owner_1407135F0* pThis);   // 0x00000001407135F0
bool sub_0000000140716F20(CodedInput_14122C5C0* input, Message_140756570* value);   // 0x0000000140716F20
struct Sub_1407136B0;
struct Message_1407136B0;
struct Message_140717040;
Sub_1407136B0* sub_00000001407136B0(Message_1407136B0* pThis);   // 0x00000001407136B0
bool sub_0000000140717040(CodedInput_14122C5C0* input, Message_140717040* value);   // 0x0000000140717040
struct Object_140713740;
struct Owner_140713740;
struct Message_140755440;
Object_140713740* sub_0000000140713740(Owner_140713740* pThis);   // 0x0000000140713740
bool sub_0000000140717230(CodedInput_14122C5C0* input, Message_140755440* value);   // 0x0000000140717230
struct sub_000000014074A1C0_Msg;
struct Owner_1407137D0;
struct Message_14074A440;
sub_000000014074A1C0_Msg* sub_00000001407137D0(Owner_1407137D0* pThis);   // 0x00000001407137D0
bool sub_0000000140717350(CodedInput_14122C5C0* input, Message_14074A440* value);   // 0x0000000140717350
struct Data_140713840;
struct Owner_140713840;
struct Message_140751240;
Data_140713840* sub_0000000140713840(Owner_140713840* pThis);   // 0x0000000140713840
bool sub_0000000140717470(CodedInput_14122C5C0* input, Message_140751240* value);   // 0x0000000140717470
struct Child_1407138E0;
struct Message_1407138E0;
struct Message_140757610;
Child_1407138E0* sub_00000001407138E0(Message_1407138E0* pThis);   // 0x00000001407138E0
bool sub_0000000140717590(CodedInput_14122C5C0* input, Message_140757610* value);   // 0x0000000140717590
struct Message_140713970;
struct Owner_140713970;
struct Message_1407176B0;
Message_140713970* sub_0000000140713970(Owner_140713970* pThis);   // 0x0000000140713970
bool sub_00000001407176B0(CodedInput_14122C5C0* input, Message_1407176B0* value);   // 0x00000001407176B0
struct Sub_1407154F0_11;
struct Message_14074D700;
Sub_1407154F0_11* MutableChild(Message_1407154F0* pThis);   // 0x0000000140713A20
bool sub_0000000140717910(CodedInput_14122C5C0* input, Message_14074D700* value);   // 0x0000000140717910
struct Sub_1407154F0_12;
struct Message_1407534C0;
Sub_1407154F0_12* sub_0000000140713AE0(Message_1407154F0* pThis);   // 0x0000000140713AE0
bool sub_0000000140717A30(CodedInput_14122C5C0* input, Message_1407534C0* value);   // 0x0000000140717A30
struct Object_140713BB0;
struct Owner_140713BB0;
struct Message_140752480;
Object_140713BB0* sub_0000000140713BB0(Owner_140713BB0* pThis);   // 0x0000000140713BB0
bool sub_0000000140717B50(CodedInput_14122C5C0* input, Message_140752480* value);   // 0x0000000140717B50

// A generated protobuf message (2.x).
struct Message_1407154F0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    Message_1407133C0* pField1;
    Message_140713480* pField2;
    Message_140713540* pField3;
    Message_1407135F0* pField4;
    Sub_1407136B0* pField5;
    Object_140713740* pField6;
    sub_000000014074A1C0_Msg* pField7;
    Data_140713840* pField8;
    Child_1407138E0* pField9;
    Message_140713970* pField10;
    Sub_1407154F0_11* pField11;
    Sub_1407154F0_12* pField12;
    Object_140713BB0* pField13;

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x00000001407154F0
bool Message_1407154F0::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(ReadMessage_1407148D0(input, sub_00000001407133C0(reinterpret_cast<Owner_1407133C0*>(this))));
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
                DO_(sub_00000001407130C0(input, reinterpret_cast<Message_140748F50*>(sub_0000000140713480(reinterpret_cast<Owner_140713480*>(this)))));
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
                DO_(sub_0000000140716E00(input, reinterpret_cast<Message_140750000*>(sub_0000000140713540(reinterpret_cast<Owner_140713540*>(this)))));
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
                DO_(sub_0000000140716F20(input, reinterpret_cast<Message_140756570*>(sub_00000001407135F0(reinterpret_cast<Owner_1407135F0*>(this)))));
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
                DO_(sub_0000000140717040(input, reinterpret_cast<Message_140717040*>(sub_00000001407136B0(reinterpret_cast<Message_1407136B0*>(this)))));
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
                DO_(sub_0000000140717230(input, reinterpret_cast<Message_140755440*>(sub_0000000140713740(reinterpret_cast<Owner_140713740*>(this)))));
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
                DO_(sub_0000000140717350(input, reinterpret_cast<Message_14074A440*>(sub_00000001407137D0(reinterpret_cast<Owner_1407137D0*>(this)))));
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
                DO_(sub_0000000140717470(input, reinterpret_cast<Message_140751240*>(sub_0000000140713840(reinterpret_cast<Owner_140713840*>(this)))));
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
                DO_(sub_0000000140717590(input, reinterpret_cast<Message_140757610*>(sub_00000001407138E0(reinterpret_cast<Message_1407138E0*>(this)))));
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
                DO_(sub_00000001407176B0(input, reinterpret_cast<Message_1407176B0*>(sub_0000000140713970(reinterpret_cast<Owner_140713970*>(this)))));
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
                DO_(sub_0000000140717910(input, reinterpret_cast<Message_14074D700*>(MutableChild(this))));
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
                DO_(sub_0000000140717A30(input, reinterpret_cast<Message_1407534C0*>(sub_0000000140713AE0(this))));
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
                DO_(sub_0000000140717B50(input, reinterpret_cast<Message_140752480*>(sub_0000000140713BB0(reinterpret_cast<Owner_140713BB0*>(this)))));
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

