// 0x000000014118B0A0  Writes the message's optional bool fields 1-4, then any unknown fields.
struct Node_14118B0A0
{
    void* p0;
    void* p8;
};

struct Metadata_14118B0A0
{
    Node_14118B0A0* pNode;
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

static __declspec(noinline) unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget);

// 0x000000014071CC80
static unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct Message_14118B0A0
{
    void* pVtbl;
    Metadata_14118B0A0 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    unsigned char bFirst;   // 0x18
    unsigned char bSecond;   // 0x19
    unsigned char bThird;   // 0x1A
    unsigned char bFourth;   // 0x1B

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
};

// 0x000000014118B0A0
unsigned char* Message_14118B0A0::SerializeWithCachedSizesToArray(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014071CC80(1, bFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_000000014071CC80(2, bSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_000000014071CC80(3, bThird, pTarget);
    if (HasBit(3))
        pTarget = sub_000000014071CC80(4, bFourth, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
