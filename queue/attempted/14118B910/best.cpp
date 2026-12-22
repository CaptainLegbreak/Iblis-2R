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

struct Message_14118B910;
bool sub_0000000140711F50(CodedInput_14122C5C0* input, uint32* value);   // 0x0000000140711F50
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
struct Sub_14118B910_16;
Sub_14118B910_16* sub_0000000141171390(Message_14118B910* pThis);   // 0x0000000141171390
namespace google { namespace protobuf { namespace io { class CodedInputStream; } } }
struct Object_14118ABF0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014118AD40
};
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
static inline bool ReadMessage_14118AD40(CodedInputStream* input, Object_14118ABF0* value)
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
static inline bool ReadBool(CodedInputStream* input, bool* value)
{
    unsigned long long temp;
    if (!ReadVarint64(input, &temp))
        return false;
    *value = temp != 0;
    return true;
}

// A generated protobuf message (2.x).
struct Message_14118B910
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    uint32 aHasBits[1];                     // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pField1;   // 0x18
    ProtoString_1413B9650* pField2;   // 0x20
    ProtoString_1413B9650* pField3;   // 0x28
    ProtoString_1413B9650* pField4;   // 0x30
    ProtoString_1413B9650* pField5;   // 0x38
    ProtoString_1413B9650* pField6;   // 0x40
    ProtoString_1413B9650* pField7;   // 0x48
    uint32 nField8;   // 0x50
    uint32 nField9;   // 0x54
    bool bField10;   // 0x58
    bool bField11;   // 0x59
    bool bField12;   // 0x5A
    bool bField13;   // 0x5B
    bool bField14;   // 0x5C
    bool bField15;   // 0x5D
    char _pad5E[0x2];
    Sub_14118B910_16* pField16;   // 0x60

    bool MergePartialFromCodedStream(CodedInputStream* input);
};

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
// 0x000000014118B910
bool Message_14118B910::MergePartialFromCodedStream(CodedInputStream* input)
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
                aHasBits[0] |= 0x00000001u;
                if (pField1 == g_0000000141DEAF58)
                    pField1 = NewString();
                DO_(sub_0000000140A7CB80(input, pField1));
                DO_(sub_0000000140A93B50(pField1->pData, static_cast<int>(pField1->nSize)));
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
                if (pField2 == g_0000000141DEAF58)
                    pField2 = NewString();
                DO_(sub_0000000140A7CB80(input, pField2));
                DO_(sub_0000000140A93B50(pField2->pData, static_cast<int>(pField2->nSize)));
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
                if (pField3 == g_0000000141DEAF58)
                    pField3 = NewString();
                DO_(sub_0000000140A7CB80(input, pField3));
                DO_(sub_0000000140A93B50(pField3->pData, static_cast<int>(pField3->nSize)));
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
                if (pField4 == g_0000000141DEAF58)
                    pField4 = NewString();
                DO_(sub_0000000140A7CB80(input, pField4));
                DO_(sub_0000000140A93B50(pField4->pData, static_cast<int>(pField4->nSize)));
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
                aHasBits[0] |= 0x00000010u;
                if (pField5 == g_0000000141DEAF58)
                    pField5 = NewString();
                DO_(sub_0000000140A7CB80(input, pField5));
                DO_(sub_0000000140A93B50(pField5->pData, static_cast<int>(pField5->nSize)));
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
                aHasBits[0] |= 0x00000020u;
                if (pField6 == g_0000000141DEAF58)
                    pField6 = NewString();
                DO_(sub_0000000140A7CB80(input, pField6));
                DO_(sub_0000000140A93B50(pField6->pData, static_cast<int>(pField6->nSize)));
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
                aHasBits[0] |= 0x00000040u;
                if (pField7 == g_0000000141DEAF58)
                    pField7 = NewString();
                DO_(sub_0000000140A7CB80(input, pField7));
                DO_(sub_0000000140A93B50(pField7->pData, static_cast<int>(pField7->nSize)));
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
                DO_(sub_0000000140711F50(input, &nField8));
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
                DO_(sub_0000000140711F50(input, &nField9));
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
            if (ExpectTag(input, 130)) goto parse_f16;
            break;
        }
        case 16:
        {
            if (tag == 130)
            {
            parse_f16:
                DO_(ReadMessage_14118AD40(input, reinterpret_cast<Object_14118ABF0*>(sub_0000000141171390(this))));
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

