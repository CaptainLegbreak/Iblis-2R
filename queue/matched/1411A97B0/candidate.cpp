// Ported by tools/clone_port.py from the verified 0x00000001411DC990 (sub_00000001411DC990): the same code once relocations are masked.
// Parses a message with one message field (2, the sub-message): each field-2 tag reads the sub-message in place;
// other tags are skipped into the unknown-field store.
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

static inline void Advance(CodedInputStream* input, int amount)
{
    input->pCur += amount;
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

struct Sub_0000000141073CD0;

struct Msg_0000000141073CD0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    Sub_0000000141073CD0* pSub;         // 0x18
};

struct Object_1411A5C70;
// The message's mutable sub-message accessor, as the verified tree has it.
struct Owner_141073CD0
{
    Object_1411A5C70* GetObject();   // 0x0000000141073CD0
};
bool sub_00000001406ACD30(CodedInputStream* input, Sub_0000000141073CD0* value);   // 0x00000001406ACD30
// iblis: differs verified as reading a Message_1406ACD30; the sub-message here has the same layout under its own name

#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure

// 0x00000001411A97B0
bool sub_00000001411A97B0(Msg_0000000141073CD0* pThis, CodedInputStream* input)
{
    uint32 tag;
    for (;;)
    {
        Pair_1406ACD30<uint32, bool> p = ReadTagWithCutoff(input, 127);
        tag = p.first;
        if (!p.second) goto handle_unusual;
        switch (GetTagFieldNumber(tag))
        {
        case 2:
        {
            if (tag == 18)
            {
                DO_(sub_00000001406ACD30(input, reinterpret_cast<Sub_0000000141073CD0*>(reinterpret_cast<Owner_141073CD0*>(pThis)->GetObject())));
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
            DO_(sub_00000001409F2B60(input, tag, &pThis->pMetadata));
            break;
        }
        }
    }
success:
    return true;
failure:
    return false;
}
