// Writes the message's optional sub-message fields 1 and 2, then any unknown fields.
struct Node_141251B50
{
    void* p0;
    void* p8;
};

struct Metadata_141251B50
{
    Node_141251B50* pNode;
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

struct Sub1_141251B50;

unsigned char* sub_0000000141252360(int nField, const Sub1_141251B50* pMessage, unsigned char* pTarget);   // 0x0000000141252360

struct Sub2_141251B50
{
    void* pVtbl;
    void* pMetadata;
    unsigned int nHasBits;   // 0x10
    int nCachedSize;         // 0x14

    unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget) const;   // 0x00000001412557C0
};

inline unsigned char* WriteMessageToArray(int nField, const Sub2_141251B50& tMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.SerializeWithCachedSizesToArray(pTarget);
}

struct Deletable_00000001412507B0;

extern Deletable_00000001412507B0* PublishRequest_default_instance_;   // 0x0000000141E10130
// iblis: differs this is the message's default instance; the field reads need its type

struct Deletable_00000001412507B0
{
    void* pVtbl;
    Metadata_141251B50 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    Sub1_141251B50* pSub1;          // 0x18
    Sub2_141251B50* pSub2;          // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const Sub2_141251B50& sub2() const
    {
        return pSub2 ? *pSub2 : *PublishRequest_default_instance_->pSub2;
    }

    unsigned char* SerializeWithCachedSizesToArray(unsigned char* pTarget);
};

// 0x0000000141251B50
unsigned char* Deletable_00000001412507B0::SerializeWithCachedSizesToArray(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000141252360(1, pSub1 ? pSub1 : PublishRequest_default_instance_->pSub1, pTarget);
    if (HasBit(1))
        pTarget = WriteMessageToArray(2, sub2(), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
