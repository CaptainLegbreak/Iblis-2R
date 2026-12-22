// Writes the optional sub-message field 2 (the default instance's when unset), then any unknown fields.
struct Node_141260D70
{
    void* p0;
    void* p8;
};

struct Metadata_141260D70
{
    Node_141260D70* pNode;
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

struct Child_141260D70
{
    void* pVtbl;
    void* pMetadata;            // 0x08
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14
};

unsigned char* sub_00000001411D9D80(const Child_141260D70* pChild, unsigned char* pTarget);   // 0x00000001411D9D80

inline unsigned char* WriteMessageToArray(int nField, const Child_141260D70* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pValue->nCachedSize, pTarget);
    return sub_00000001411D9D80(pValue, pTarget);
}

struct Message_141260D70;
extern Message_141260D70* g_0000000141E101D8;   // 0x0000000141E101D8
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141260D70
{
    void* pVtbl;
    Metadata_141260D70 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    Child_141260D70* pSub;          // 0x18

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const Child_141260D70* sub() const
    {
        return pSub ? pSub : g_0000000141E101D8->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141260D70
unsigned char* Message_141260D70::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = WriteMessageToArray(2, sub(), pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
