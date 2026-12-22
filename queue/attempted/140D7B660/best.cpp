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

struct Message_140D7B660;
bool sub_0000000140711F50(CodedInput_14122C5C0* input, uint32* value);   // 0x0000000140711F50
struct sub_000000014073F6D0_Object;
struct Message_14072B3E0;
struct Message_14073FB60;
sub_000000014073F6D0_Object* sub_000000014072B3E0(Message_14072B3E0* pThis);   // 0x000000014072B3E0
bool sub_0000000140724C10(CodedInput_14122C5C0* input, Message_14073FB60* value);   // 0x0000000140724C10
struct Message_14072B450;
struct Owner_14072B450;
struct Message_140750000;
Message_14072B450* sub_000000014072B450(Owner_14072B450* pThis);   // 0x000000014072B450
bool sub_0000000140716E00(CodedInput_14122C5C0* input, Message_140750000* value);   // 0x0000000140716E00
struct Message_14072B500;
struct Owner_14072B500;
struct Message_140756570;
Message_14072B500* sub_000000014072B500(Owner_14072B500* pThis);   // 0x000000014072B500
bool sub_0000000140716F20(CodedInput_14122C5C0* input, Message_140756570* value);   // 0x0000000140716F20
struct Sub_14072B5C0;
struct Message_14072B5C0;
struct Message_140717040;
Sub_14072B5C0* sub_000000014072B5C0(Message_14072B5C0* pThis);   // 0x000000014072B5C0
bool sub_0000000140717040(CodedInput_14122C5C0* input, Message_140717040* value);   // 0x0000000140717040
struct Child_140C82D80;
struct Message_14074D700;
struct Message_140C82D80
{
    Child_140C82D80* MutableChild();   // 0x0000000140C82D80
};
bool sub_0000000140717910(CodedInput_14122C5C0* input, Message_14074D700* value);   // 0x0000000140717910
static inline bool ReadBool(CodedInputStream* input, bool* value)
{
    unsigned long long temp;
    if (!ReadVarint64(input, &temp))
        return false;
    *value = temp != 0;
    return true;
}
struct Stream_140753F60;
bool sub_0000000140753F60(Stream_140753F60* pThis, unsigned int* pOut);   // 0x0000000140753F60
static inline float DecodeFloat(uint32 value)
{
    union { float f; uint32 i; };
    i = value;
    return f;
}
static inline bool ReadFloat(CodedInputStream* input, float* value)
{
    uint32 temp;
    if (!sub_0000000140753F60(reinterpret_cast<Stream_140753F60*>(input), &temp))
        return false;
    *value = DecodeFloat(temp);
    return true;
}

// A generated protobuf message (2.x).
struct Message_140D7B660
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    sub_000000014073F6D0_Object* pField1;   // 0x18
    Message_14072B450* pField2;   // 0x20
    uint32 nField10;   // 0x28
    char _pad2C[0x4];
    Message_14072B500* pField3;   // 0x30
    uint32 nField11;   // 0x38
    char _pad3C[0x4];
    bool bField6;   // 0x40
    bool bField7;   // 0x41
    bool bField8;   // 0x42
    char _pad43[0x5];
    unsigned long long nField9;   // 0x48
    char _pad50[0x4];
    float fField12;   // 0x54
    float fField13;   // 0x58
    float fField14;   // 0x5C
    float fField15;   // 0x60
    float fField16;   // 0x64
    float fField17;   // 0x68
    float fField18;   // 0x6C
    unsigned long long nField19;   // 0x70
    unsigned long long nField20;   // 0x78
    unsigned long long nField21;   // 0x80
    unsigned long long nField22;   // 0x88
    unsigned long long nField23;   // 0x90
    uint32 nField24;   // 0x98
    uint32 nField25;   // 0x9C
    float fField26;   // 0xA0
    char _padA4[0x4];
    Sub_14072B5C0* pField4;   // 0xA8
    Child_140C82D80* pField5;   // 0xB0

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000140D7B660
bool Message_140D7B660::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(sub_0000000140724C10(input, reinterpret_cast<Message_14073FB60*>(sub_000000014072B3E0(reinterpret_cast<Message_14072B3E0*>(this)))));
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
                DO_(sub_0000000140716E00(input, reinterpret_cast<Message_140750000*>(sub_000000014072B450(reinterpret_cast<Owner_14072B450*>(this)))));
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
                DO_(sub_0000000140716F20(input, reinterpret_cast<Message_140756570*>(sub_000000014072B500(reinterpret_cast<Owner_14072B500*>(this)))));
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
                DO_(sub_0000000140717040(input, reinterpret_cast<Message_140717040*>(sub_000000014072B5C0(reinterpret_cast<Message_14072B5C0*>(this)))));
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
                DO_(sub_0000000140717910(input, reinterpret_cast<Message_14074D700*>(reinterpret_cast<Message_140C82D80*>(this)->MutableChild())));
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
                DO_(ReadVarint64(input, &nField9));
                aHasBits[0] |= 0x00000100u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 85)) goto parse_f10;
            break;
        }
        case 10:
        {
            if (tag == 85)
            {
            parse_f10:
                DO_(sub_0000000140753F60(reinterpret_cast<Stream_140753F60*>(input), &nField10));
                aHasBits[0] |= 0x00000200u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 93)) goto parse_f11;
            break;
        }
        case 11:
        {
            if (tag == 93)
            {
            parse_f11:
                DO_(sub_0000000140753F60(reinterpret_cast<Stream_140753F60*>(input), &nField11));
                aHasBits[0] |= 0x00000400u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 101)) goto parse_f12;
            break;
        }
        case 12:
        {
            if (tag == 101)
            {
            parse_f12:
                DO_(ReadFloat(input, &fField12));
                aHasBits[0] |= 0x00000800u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 109)) goto parse_f13;
            break;
        }
        case 13:
        {
            if (tag == 109)
            {
            parse_f13:
                DO_(ReadFloat(input, &fField13));
                aHasBits[0] |= 0x00001000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 117)) goto parse_f14;
            break;
        }
        case 14:
        {
            if (tag == 117)
            {
            parse_f14:
                DO_(ReadFloat(input, &fField14));
                aHasBits[0] |= 0x00002000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 125)) goto parse_f15;
            break;
        }
        case 15:
        {
            if (tag == 125)
            {
            parse_f15:
                DO_(ReadFloat(input, &fField15));
                aHasBits[0] |= 0x00004000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 133)) goto parse_f16;
            break;
        }
        case 16:
        {
            if (tag == 133)
            {
            parse_f16:
                DO_(ReadFloat(input, &fField16));
                aHasBits[0] |= 0x00008000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 141)) goto parse_f17;
            break;
        }
        case 17:
        {
            if (tag == 141)
            {
            parse_f17:
                DO_(ReadFloat(input, &fField17));
                aHasBits[0] |= 0x00010000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 149)) goto parse_f18;
            break;
        }
        case 18:
        {
            if (tag == 149)
            {
            parse_f18:
                DO_(ReadFloat(input, &fField18));
                aHasBits[0] |= 0x00020000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 152)) goto parse_f19;
            break;
        }
        case 19:
        {
            if (tag == 152)
            {
            parse_f19:
                DO_(ReadVarint64(input, &nField19));
                aHasBits[0] |= 0x00040000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 160)) goto parse_f20;
            break;
        }
        case 20:
        {
            if (tag == 160)
            {
            parse_f20:
                DO_(ReadVarint64(input, &nField20));
                aHasBits[0] |= 0x00080000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 168)) goto parse_f21;
            break;
        }
        case 21:
        {
            if (tag == 168)
            {
            parse_f21:
                DO_(ReadVarint64(input, &nField21));
                aHasBits[0] |= 0x00100000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 176)) goto parse_f22;
            break;
        }
        case 22:
        {
            if (tag == 176)
            {
            parse_f22:
                DO_(ReadVarint64(input, &nField22));
                aHasBits[0] |= 0x00200000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 184)) goto parse_f23;
            break;
        }
        case 23:
        {
            if (tag == 184)
            {
            parse_f23:
                DO_(ReadVarint64(input, &nField23));
                aHasBits[0] |= 0x00400000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 192)) goto parse_f24;
            break;
        }
        case 24:
        {
            if (tag == 192)
            {
            parse_f24:
                DO_(sub_0000000140711F50(input, &nField24));
                aHasBits[0] |= 0x00800000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 200)) goto parse_f25;
            break;
        }
        case 25:
        {
            if (tag == 200)
            {
            parse_f25:
                DO_(sub_0000000140711F50(input, &nField25));
                aHasBits[0] |= 0x01000000u;
            }
            else
            {
                goto handle_unusual;
            }
            if (ExpectTag(input, 213)) goto parse_f26;
            break;
        }
        case 26:
        {
            if (tag == 213)
            {
            parse_f26:
                DO_(ReadFloat(input, &fField26));
                aHasBits[0] |= 0x02000000u;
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

