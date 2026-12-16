
## 2r-7a4c (claude), 2026-12-13 23:23:57

# 0x14128BB80 (lite protobuf serialize: int field 1, message field 2, unknown fields)

Closest: 118 vs 113 bytes. Structure matches (WriteInt32, write sub-message with the default instance's field as fallback, then the unknown-field tail call).

Blocker: the original calls sub_14128D030 with rcx left unset (the field number argument was dropped by LTCG), so it never moves `this` into rcx and keeps the target in r8 throughout. Without LTCG we must pass something in rcx and the register allocation shifts. The second has-bit is also re-read and tested as `shr eax,1; test al,1`.

## 2r-m2s6 (claude), 2026-12-16 14:54:05

# 0x14128BB80: protobuf serializer, int32 field 1 + sub-message field 2 + unknown fields (2r-m2s6)

## Owner action (two parts)
1. Add 0x14128D030 and 0x141282760, each with `"dropped": [0]`, to build/ltcg_dropped_args.json.
2. match.py strips dropped-argument setups only in the target function (`ltcg.strip(obj, tsym[0], ...)`). Here the
   second dropped call is inside the in-unit helper 0x14128D030, so helpers compared along with the target need the
   same stripping. The entries alone are not enough for this function.

## Evidence
- Both are WriteMessageNoVirtualToArray with field number 2 propagated: constant tag, rcx never read as an argument.
- A scan of all functions in build/functions.json: 0x14128D030 has one call site (this function), 0x141282760 has six
  (from 0x141207B00, 0x14127EA40, 0x1412805D0, 0x14128A260, 0x14128D030, 0x1412AC360). None of the seven sets rcx.

## State
- Target: differs only by our field-number setup before the call to 0x14128D030.
- 0x14128D030: byte-equal (298 B, all unwind entries) when compared as the target with the 0x141282760 entry added to
  ltcg.table() in memory; otherwise only our field-number setup differs.
- 0x141282760 (166 B) and all scalar/string writers in the unit: byte-equal today.
- No prototype was faked. The json was not edited.

## Levers
- `if (HasFields()) pTarget = Get(pTarget); return pTarget;` at the end of the inlined sub-serializers (made 0x141282760 equal).
- The bool field goes through an inline WriteBoolToArray(field, bool, target) so the value loads before the tag store.
- The repeated field's Get carries protobuf's two release GOOGLE_DCHECKs.

## Source

```cpp
// Writes the message's optional int32 field 1 and sub-message field 2, then any unknown fields.
struct Node_14128BB80
{
    void* p0;
    void* p8;
};

struct Metadata_14128BB80
{
    Node_14128BB80* pNode;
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

// The 64-bit varint writer (middleware), defined here as LTCG saw it: callers keep values in r11 across it.
static __declspec(noinline) unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget)
{
    unsigned int nPart0 = static_cast<unsigned int>(nValue);
    unsigned int nPart1 = static_cast<unsigned int>(nValue >> 28);
    unsigned int nPart2 = static_cast<unsigned int>(nValue >> 56);
    int nSize;

    if (nPart2 == 0)
    {
        if (nPart1 == 0)
        {
            if (nPart0 < (1 << 14))
            {
                if (nPart0 < (1 << 7)) { nSize = 1; goto size1; }
                else { nSize = 2; goto size2; }
            }
            else
            {
                if (nPart0 < (1 << 21)) { nSize = 3; goto size3; }
                else { nSize = 4; goto size4; }
            }
        }
        else
        {
            if (nPart1 < (1 << 14))
            {
                if (nPart1 < (1 << 7)) { nSize = 5; goto size5; }
                else { nSize = 6; goto size6; }
            }
            else
            {
                if (nPart1 < (1 << 21)) { nSize = 7; goto size7; }
                else { nSize = 8; goto size8; }
            }
        }
    }
    else
    {
        if (nPart2 < (1 << 7)) { nSize = 9; goto size9; }
        else { nSize = 10; goto size10; }
    }

size10: pTarget[9] = static_cast<unsigned char>((nPart2 >> 7) | 0x80);
size9:  pTarget[8] = static_cast<unsigned char>(nPart2 | 0x80);
size8:  pTarget[7] = static_cast<unsigned char>((nPart1 >> 21) | 0x80);
size7:  pTarget[6] = static_cast<unsigned char>((nPart1 >> 14) | 0x80);
size6:  pTarget[5] = static_cast<unsigned char>((nPart1 >> 7) | 0x80);
size5:  pTarget[4] = static_cast<unsigned char>(nPart1 | 0x80);
size4:  pTarget[3] = static_cast<unsigned char>((nPart0 >> 21) | 0x80);
size3:  pTarget[2] = static_cast<unsigned char>((nPart0 >> 14) | 0x80);
size2:  pTarget[1] = static_cast<unsigned char>((nPart0 >> 7) | 0x80);
size1:  pTarget[0] = static_cast<unsigned char>(nPart0 | 0x80);

    pTarget[nSize - 1] &= 0x7F;
    return pTarget + nSize;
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

static __declspec(noinline) unsigned char* sub_0000000140711FE0(int nField, unsigned long long nValue, unsigned char* pTarget);

// 0x0000000140711FE0
static unsigned char* sub_0000000140711FE0(int nField, unsigned long long nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return sub_0000000140A6BAE0(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct Item_141282760
{
    void* pVtbl;
    Metadata_14128BB80 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    unsigned long long nValue1;     // 0x18
    int nValue2;                    // 0x20
    int nValue3;                    // 0x24

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if ((unsigned char)(nHasBits >> 0) & 1)
            pTarget = sub_0000000140711FE0(1, nValue1, pTarget);
        if ((unsigned char)(nHasBits >> 1) & 1)
            pTarget = sub_0000000140719C70(2, nValue2, pTarget);
        if ((unsigned char)(nHasBits >> 2) & 1)
            pTarget = sub_0000000140719C70(3, nValue3, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// WriteMessageNoVirtualToArray with the element's serializer inlined and field number 2 propagated, as LTCG built it.
static __declspec(noinline) unsigned char* sub_0000000141282760(int nField, const Item_141282760& tMessage, unsigned char* pTarget);

// 0x0000000141282760
static unsigned char* sub_0000000141282760(int nField, const Item_141282760& tMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(0x12, pTarget);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}

struct RepeatedPtrFieldBase
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nTotalSize;      // 0x0C

    int size() const
    {
        return nSize;
    }

    template <typename T>
    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *static_cast<T*>(ppElements[nIndex]);
    }
};

inline unsigned char* WriteBoolToArray(int nField, bool bValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget);
    *pTarget++ = bValue ? 1 : 0;
    return pTarget;
}

struct Sub_14128D030
{
    void* pVtbl;
    Metadata_14128BB80 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    unsigned long long nValue1;     // 0x18
    RepeatedPtrFieldBase tItems;    // 0x20
    void* pUnknown30;               // 0x30
    String_140713C40* pString3;     // 0x38
    String_140713C40* pString4;     // 0x40
    String_140713C40* pString5;     // 0x48
    bool bValue6;                   // 0x50

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if ((unsigned char)(nHasBits >> 0) & 1)
            pTarget = sub_0000000140711FE0(1, nValue1, pTarget);
        for (int i = 0; i < tItems.size(); i++)
            pTarget = sub_0000000141282760(2, tItems.Get<Item_141282760>(i), pTarget);
        if ((unsigned char)(nHasBits >> 2) & 1)
            pTarget = sub_0000000140713C40(3, pString3, pTarget);
        if ((unsigned char)(nHasBits >> 3) & 1)
            pTarget = sub_0000000140713C40(4, pString4, pTarget);
        if ((unsigned char)(nHasBits >> 4) & 1)
            pTarget = sub_0000000140713C40(5, pString5, pTarget);
        if ((unsigned char)(nHasBits >> 5) & 1)
        {
            pTarget = WriteBoolToArray(6, bValue6, pTarget);
        }
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// WriteMessageNoVirtualToArray with the sub-message's serializer inlined and field number 2 propagated, as LTCG built it.
static __declspec(noinline) unsigned char* sub_000000014128D030(int nField, const Sub_14128D030* pMessage, unsigned char* pTarget);

// 0x000000014128D030
static unsigned char* sub_000000014128D030(int nField, const Sub_14128D030* pMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(0x12, pTarget);
    pTarget = WriteVarint32ToArray(pMessage->nCachedSize, pTarget);
    return pMessage->Serialize(pTarget);
}

struct Message_14128BB80;

extern Message_14128BB80* g_0000000141E10380;   // 0x0000000141E10380
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_14128BB80
{
    void* pVtbl;
    Metadata_14128BB80 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    Sub_14128D030* pSub;            // 0x18
    int nValue;                     // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014128BB80
unsigned char* Message_14128BB80::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000140719C70(1, nValue, pTarget);
    if ((unsigned char)(nHasBits >> 1) & 1)
        pTarget = sub_000000014128D030(2, pSub ? pSub : g_0000000141E10380->pSub, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
```
