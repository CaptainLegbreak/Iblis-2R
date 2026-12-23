// Writes the message's optional sub-message field 2 (itself one optional varint64 field 1, inlined), then any unknown fields.
struct Node_14122E1C0
{
    void* p0;
    void* p8;
};

struct Metadata_14122E1C0
{
    Node_14122E1C0* pNode;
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

inline unsigned char* WriteTagToArray(int nField, int nType, unsigned char* pTarget)
{
    unsigned int nTag = static_cast<unsigned int>((nField << 3) | nType);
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

// WriteUInt64ToArray, defined here as LTCG saw it: its caller keeps a value in r11 across it.
static __declspec(noinline) unsigned char* sub_0000000140711FE0(int nField, unsigned long long nValue, unsigned char* pTarget);

// 0x0000000140711FE0
static unsigned char* sub_0000000140711FE0(int nField, unsigned long long nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a varint64 field writer
{
    return sub_0000000140A6BAE0(nValue, WriteTagToArray(nField, 0, pTarget));
}

struct Sub_14122E1C0
{
    void* pVtbl;
    Metadata_14122E1C0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    unsigned long long nValue;      // 0x18

    int GetCachedSize() const
    {
        return nCachedSize;
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nHasBits & 1)
            pTarget = sub_0000000140711FE0(1, nValue, pTarget);
        if (tMetadata.HasFields())
            return tMetadata.Get(pTarget);
        return pTarget;
    }
};

inline unsigned char* WriteMessageToArray(int nField, const Sub_14122E1C0& tValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(nField, 2, pTarget);
    pTarget = WriteVarint32ToArray(tValue.GetCachedSize(), pTarget);
    return tValue.Serialize(pTarget);
}

struct Deletable_000000014122BDE0;
extern Deletable_000000014122BDE0* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000
// iblis: differs this unit reads the default instance's sub-message pointer at 0x18

struct Deletable_000000014122BDE0
{
    void* pVtbl;
    Metadata_14122E1C0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    Sub_14122E1C0* pSub;            // 0x18

    const Sub_14122E1C0& sub() const
    {
        return pSub ? *pSub : *UnblockPlayerRequest_default_instance_->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014122E1C0
unsigned char* Deletable_000000014122BDE0::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = WriteMessageToArray(2, sub(), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
