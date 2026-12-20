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

struct Message_141275650;
bool sub_0000000140711F50(CodedInput_14122C5C0* input, uint32* value);   // 0x0000000140711F50
struct SubMessage_141199C50;
struct Message_141199C50;
SubMessage_141199C50* sub_0000000141199C50(Message_141199C50* pThis);   // 0x0000000141199C50
bool sub_00000001411AC5C0(CodedInput_14122C5C0* input, SubMessage_141199C50* value);   // 0x00000001411AC5C0
struct Sub_141271C90;
struct Message_141271C90;
Sub_141271C90* sub_0000000141271C90(Message_141271C90* pThis);   // 0x0000000141271C90
struct Value_141271D20;
struct Owner_141271D20;
Value_141271D20* sub_0000000141271D20(Owner_141271D20* pThis);   // 0x0000000141271D20
bool sub_0000000141279BC0(CodedInput_14122C5C0* input, Value_141271D20* value);   // 0x0000000141279BC0
struct SubMessage_141271DB0;
struct Message_141271DB0;
struct Message_141279DB0;
SubMessage_141271DB0* sub_0000000141271DB0(Message_141271DB0* pThis);   // 0x0000000141271DB0
bool sub_0000000141279DB0(CodedInput_14122C5C0* input, Message_141279DB0* value);   // 0x0000000141279DB0
struct Msg_141271E40;
struct Owner_141271E40;
Msg_141271E40* sub_0000000141271E40(Owner_141271E40* pThis);   // 0x0000000141271E40
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline ProtoString_1413B9650* NewString()
{
    void* pMem = GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10);
    if (pMem == nullptr)
        return nullptr;
    return new (pMem) ProtoString_1413B9650();
}


bool sub_0000000140A7CB80(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CB80
bool sub_0000000140A93B50(const char* pData, int nSize);   // 0x0000000140A93B50
static inline bool ReadBool(CodedInputStream* input, bool* value)
{
    unsigned long long temp;
    if (!ReadVarint64(input, &temp))
        return false;
    *value = temp != 0;
    return true;
}

// A generated protobuf message (2.x).
struct Message_141275650
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_141199C50* pField1;   // 0x18
    Sub_141271C90* pField2;   // 0x20
    Value_141271D20* pField4;   // 0x28
    SubMessage_141271DB0* pField5;   // 0x30
    uint32 nField3;   // 0x38
    bool bField7;   // 0x3C
    char _pad3D[0x3];
    unsigned long long nField6;   // 0x40
    Msg_141271E40* pField8;   // 0x48
    ProtoString_1413B9650* pField9;   // 0x50
    uint32 nField10;   // 0x58

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x0000000141275650
bool Message_141275650::MergePartialFromCodedStream(CodedInputStream* input)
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
                DO_(sub_00000001411AC5C0(input, sub_0000000141199C50(reinterpret_cast<Message_141199C50*>(this))));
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
                DO_(sub_00000001411AC5C0(input, reinterpret_cast<SubMessage_141199C50*>(sub_0000000141271C90(reinterpret_cast<Message_141271C90*>(this)))));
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
                DO_(sub_0000000140711F50(input, &nField3));
                aHasBits[0] |= 0x00000004u;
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
                DO_(sub_0000000141279BC0(input, sub_0000000141271D20(reinterpret_cast<Owner_141271D20*>(this))));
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
                DO_(sub_0000000141279DB0(input, reinterpret_cast<Message_141279DB0*>(sub_0000000141271DB0(reinterpret_cast<Message_141271DB0*>(this)))));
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
            if (ExpectTag(input, 66)) goto parse_f8;
            break;
        }
        case 8:
        {
            if (tag == 66)
            {
            parse_f8:
                DO_(sub_0000000141279DB0(input, reinterpret_cast<Message_141279DB0*>(sub_0000000141271E40(reinterpret_cast<Owner_141271E40*>(this)))));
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
                aHasBits[0] |= 0x00000100u;
                if (pField9 == g_0000000141DEAF58)
                    pField9 = NewString();
                DO_(sub_0000000140A7CB80(input, pField9));
                DO_(sub_0000000140A93B50(pField9->pData, static_cast<int>(pField9->nSize)));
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
                DO_(sub_0000000140711F50(input, &nField10));
                aHasBits[0] |= 0x00000200u;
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

