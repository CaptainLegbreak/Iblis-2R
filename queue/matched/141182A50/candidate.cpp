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

struct Message_141182A50;
struct Value_141181340;
struct Owner_141181340;
struct Message_141183E50;
Value_141181340* sub_0000000141181340(Owner_141181340* pThis);   // 0x0000000141181340
bool sub_0000000141183E50(CodedInput_1411A7D50* input, Message_141183E50* value);   // 0x0000000141183E50
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline ProtoString_14132B2C0* NewString()
{
    void* pMem = GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10);
    if (pMem == nullptr)
        return nullptr;
    return new (pMem) ProtoString_14132B2C0();
}


bool sub_0000000140A02E70(CodedInput_1411A7D50* pInput, ProtoString_14132B2C0* pValue);   // 0x0000000140A02E70
bool sub_0000000140A19E20(const char* pData, int nSize);   // 0x0000000140A19E20
struct Message_1411813D0;
struct Owner_1411813D0;
Message_1411813D0* sub_00000001411813D0(Owner_1411813D0* pThis);   // 0x00000001411813D0
bool sub_0000000141181E80(Message_1411813D0* pThis, CodedInput_1411A7D50* pInput);   // 0x0000000141181E80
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
static inline bool ReadMessage_141181E80(CodedInputStream* input, Message_1411813D0* value)
{
    uint32 length;
    if (!ReadVarint32Clean(input, &length))
        return false;
    if (!IncrementRecursionDepth(input))
        return false;
    int limit = sub_00000001409F1180(input, length);
    if (!sub_0000000141181E80(value, input))
        return false;
    if (!ConsumedEntireMessage(input))
        return false;
    PopLimit(input, limit);
    DecrementRecursionDepth(input);
    return true;
}
bool sub_0000000140A02F20(CodedInput_1411A7D50* pInput, ProtoString_14132B2C0* pValue);   // 0x0000000140A02F20

// A generated protobuf message (2.x).
struct Message_141182A50
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    Value_141181340* pField1;   // 0x18
    ProtoString_14132B2C0* pField2;   // 0x20
    ProtoString_14132B2C0* pField3;   // 0x28
    ProtoString_14132B2C0* pField4;   // 0x30
    unsigned long long nField5;   // 0x38
    unsigned long long nField6;   // 0x40
    Message_1411813D0* pField7;   // 0x48
    ProtoString_14132B2C0* pField8;   // 0x50
    unsigned long long nField9;   // 0x58

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000141182A50
bool Message_141182A50::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(sub_0000000141183E50(input, reinterpret_cast<Message_141183E50*>(sub_0000000141181340(reinterpret_cast<Owner_141181340*>(this)))));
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
                aHasBits[0] |= 0x00000002u;
                if (pField2 == g_0000000141CFBD30)
                    pField2 = NewString();
                DO_(sub_0000000140A02E70(input, pField2));
                DO_(sub_0000000140A19E20(pField2->pData, static_cast<int>(pField2->nSize)));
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
                aHasBits[0] |= 0x00000004u;
                if (pField3 == g_0000000141CFBD30)
                    pField3 = NewString();
                DO_(sub_0000000140A02E70(input, pField3));
                DO_(sub_0000000140A19E20(pField3->pData, static_cast<int>(pField3->nSize)));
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
                aHasBits[0] |= 0x00000008u;
                if (pField4 == g_0000000141CFBD30)
                    pField4 = NewString();
                DO_(sub_0000000140A02E70(input, pField4));
                DO_(sub_0000000140A19E20(pField4->pData, static_cast<int>(pField4->nSize)));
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
                DO_(ReadVarint64(input, &nField5));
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
                DO_(ReadVarint64(input, &nField6));
                aHasBits[0] |= 0x00000020u;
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
                DO_(ReadMessage_141181E80(input, sub_00000001411813D0(reinterpret_cast<Owner_1411813D0*>(this))));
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
                aHasBits[0] |= 0x00000080u;
                if (pField8 == g_0000000141CFBD30)
                    pField8 = NewString();
                DO_(sub_0000000140A02F20(input, pField8));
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

