
## 2r-7a4c (claude), 2026-12-13 23:54:20

# 0x14120EE60 (lite protobuf serialize: message field, bool field 12, unknown fields)

Closest: 117 vs 114 bytes (candidate.cpp). Structure, has-bit tests (byte test, then `shr eax,1; test al,1`
via HasField()/HasValue() accessors as in matched 0x1411BD720) and the unknown-field tail call all match.

Residue: the original keeps the running target pointer in r8 from entry (`mov r8,rdx` before the first branch,
`mov r8,rax` after each call, `mov rdx,r8` before the tail call), and loads the sub-message straight into rdx.
Ours keeps the target in rdx and shuffles it into r8 before each call. The call to sub_14121AE30 is made with rcx
left as `this` (never set), the same LTCG-dropped-argument shape as 0x14128BB80. Tried: a local copy of the target,
the fallback expression inline in the call, and a const& field() accessor.

## 2r-m2s6 (claude), 2026-12-16 14:53:42

# 0x14120EE60: protobuf serializer, sub-message field 1 + bool field 12 + unknown fields (2r-m2s6)

## Owner action
Add 0x14121AE30 with `"dropped": [0]` to build/ltcg_dropped_args.json. With that one entry the source below is EQUAL
as is (checked by running match.run with the entry added to ltcg.table() in memory; the file was not edited).

## Evidence
- 0x14121AE30 is WriteMessageNoVirtualToArray with field number 1 propagated: its tag is a constant and it never reads rcx.
- A scan of all functions in build/functions.json finds exactly one call to it (from this function), and that site sets no rcx.
- `ltcg.py --scan` cannot find it by itself (fewer than 20 sites, and it never drops rcx), so it needs a manual entry.

## State
Without the entry the only difference is our 5-byte setup of the field number before that call. Every helper defined in
the source is byte-equal, including 0x14121AE30 (269 B) and 0x14118E0E0 (224 B).
No prototype was faked (no `this` in rcx, no uninitialised argument).

## What made the writers match
- Field writers and sub-message writers as `static __declspec(noinline)` with their real bodies.
- Has-bits of a sub-message as `(unsigned char)(nHasBits >> n) & 1`.
- End an inlined sub-serializer with `if (HasFields()) pTarget = Get(pTarget); return pTarget;`; the early-return form
  puts the has-bits in the wrong register.
- A writer with a run-time field number nests its calls: `Serialize(WriteVarint32(size, WriteTag(tag, p)))`.

## Source

```cpp
// Writes the message's optional sub-message field 1 and bool field 12, then any unknown fields.
struct Node_14120EE60
{
    void* p0;
    void* p8;
};

struct Metadata_14120EE60
{
    Node_14120EE60* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
static __declspec(noinline) unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = (unsigned char)(nValue | 0x80);
    if (nValue >= (1 << 7))
    {
        pTarget[1] = (unsigned char)((nValue >> 7) | 0x80);
        if (nValue >= (1 << 14))
        {
            pTarget[2] = (unsigned char)((nValue >> 14) | 0x80);
            if (nValue >= (1 << 21))
            {
                pTarget[3] = (unsigned char)((nValue >> 21) | 0x80);
                if (nValue >= (1 << 28))
                {
                    pTarget[4] = (unsigned char)(nValue >> 28);
                    return pTarget + 5;
                }
                pTarget[3] &= 0x7F;
                return pTarget + 4;
            }
            pTarget[2] &= 0x7F;
            return pTarget + 3;
        }
        pTarget[1] &= 0x7F;
        return pTarget + 2;
    }
    pTarget[0] &= 0x7F;
    return pTarget + 1;
}

inline unsigned char* WriteVarint32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = (unsigned char)nValue;
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

inline unsigned char* WriteTagToArray(unsigned int nTag, unsigned char* pTarget)
{
    if (nTag < (1 << 7))
    {
        pTarget[0] = static_cast<unsigned char>(nTag);
        return pTarget + 1;
    }
    else if (nTag < (1 << 14))
    {
        pTarget[0] = static_cast<unsigned char>(nTag | 0x80);
        pTarget[1] = static_cast<unsigned char>(nTag >> 7);
        return pTarget + 2;
    }
    return sub_0000000140A6B9B0(nTag, pTarget);
}

inline unsigned char* WriteLittleEndian32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = static_cast<unsigned char>(nValue);
    pTarget[1] = static_cast<unsigned char>(nValue >> 8);
    pTarget[2] = static_cast<unsigned char>(nValue >> 16);
    pTarget[3] = static_cast<unsigned char>(nValue >> 24);
    return pTarget + sizeof(nValue);
}

static __declspec(noinline) unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);

// 0x0000000140A6C720
static unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteLittleEndian32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 5), pTarget));
}

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries still shape the frame.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct String_140713C40
{
    const char* pData;
    int nSize;
};

static __declspec(noinline) unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget);

// 0x0000000140713C40
static unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a string field writer
{
    GOOGLE_DCHECK(pValue->nSize >= 0);
    GOOGLE_DCHECK(pValue->nSize <= 0x7FFFFFFF);
    pTarget = WriteVarint32ToArray(pValue->nSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget));
    int nSize = pValue->nSize;
    memcpy(pTarget, pValue->pData, nSize);
    return pTarget + nSize;
}

static __declspec(noinline) unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

static __declspec(noinline) unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget);

// 0x000000014071CC80
static unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct IMessage
{
    void* pVtbl;
    Metadata_14120EE60 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    unsigned int nValue1;           // 0x18
    unsigned int nValue2;           // 0x1C
    int nValue3;                    // 0x20

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if ((unsigned char)(nHasBits >> 0) & 1)
            pTarget = sub_0000000140A6C720(1, nValue1, pTarget);
        if ((unsigned char)(nHasBits >> 1) & 1)
            pTarget = sub_0000000140A6C720(2, nValue2, pTarget);
        if ((unsigned char)(nHasBits >> 2) & 1)
            pTarget = sub_0000000140719C70(3, nValue3, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

static __declspec(noinline) unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);

// 0x000000014118E0E0
static unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: WriteMessageNoVirtualToArray with the sub-message's serializer inlined
{
    return pMessage->Serialize(WriteVarint32ToArray(pMessage->nCachedSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget)));
}

struct Sub_14121AE30;

extern Sub_14121AE30* g_0000000141E0F918;   // 0x0000000141E0F918
// iblis: differs this is the message's default instance; the field reads need its type

struct Sub_14121AE30
{
    void* pVtbl;
    Metadata_14120EE60 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    String_140713C40* pString2;     // 0x18
    IMessage* pMessage3;            // 0x20
    unsigned int nValue1;           // 0x28
    int nValue10;                   // 0x2C
    String_140713C40* pString4;     // 0x30
    String_140713C40* pString5;     // 0x38

    IMessage* message3() const
    {
        return pMessage3 ? pMessage3 : g_0000000141E0F918->pMessage3;
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if ((unsigned char)(nHasBits >> 0) & 1)
            pTarget = sub_0000000140A6C720(1, nValue1, pTarget);
        if ((unsigned char)(nHasBits >> 1) & 1)
            pTarget = sub_0000000140713C40(2, pString2, pTarget);
        if ((unsigned char)(nHasBits >> 2) & 1)
            pTarget = sub_000000014118E0E0(3, message3(), pTarget);
        if ((unsigned char)(nHasBits >> 3) & 1)
            pTarget = sub_0000000140713C40(4, pString4, pTarget);
        if ((unsigned char)(nHasBits >> 4) & 1)
            pTarget = sub_0000000140713C40(5, pString5, pTarget);
        if ((unsigned char)(nHasBits >> 5) & 1)
            pTarget = sub_0000000140719C70(10, nValue10, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// WriteMessageNoVirtualToArray with the sub-message's serializer inlined and field number 1 propagated, as LTCG built it.
static __declspec(noinline) unsigned char* sub_000000014121AE30(int nField, const Sub_14121AE30* pMessage, unsigned char* pTarget);

// 0x000000014121AE30
static unsigned char* sub_000000014121AE30(int nField, const Sub_14121AE30* pMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(0xA, pTarget);
    pTarget = WriteVarint32ToArray(pMessage->nCachedSize, pTarget);
    return pMessage->Serialize(pTarget);
}

struct Message_14120EE60;

extern Message_14120EE60* g_0000000141E0FE60;   // 0x0000000141E0FE60
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_14120EE60
{
    void* pVtbl;
    Metadata_14120EE60 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    Sub_14121AE30* pSub;            // 0x18
    unsigned char bValue;           // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014120EE60
unsigned char* Message_14120EE60::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014121AE30(1, pSub ? pSub : g_0000000141E0FE60->pSub, pTarget);
    if ((unsigned char)(nHasBits >> 1) & 1)
        pTarget = sub_000000014071CC80(12, bValue, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
```
