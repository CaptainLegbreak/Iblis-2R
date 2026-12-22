// Writes two sub-message fields inline when set, then any unknown fields.
struct Node_141211680
{
    void* p0;
    void* p8;
};

struct Metadata_141211680
{
    Node_141211680* pNode;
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
        *pTarget = static_cast<unsigned char>(nValue);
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

struct SubMessageA_141211680
{
    char aPad[0x14];
    int nCachedSize;
    unsigned char* SerializeA(unsigned char* pTarget) const;   // 0x0000000141186C30
};

struct SubMessageB_141211680
{
    char aPad[0x14];
    int nCachedSize;
    unsigned char* SerializeB(unsigned char* pTarget) const;   // 0x0000000141178F40
};

inline unsigned char* WriteMessageAToArray(int nField, const SubMessageA_141211680* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(static_cast<unsigned int>(pValue->nCachedSize), pTarget);
    return pValue->SerializeA(pTarget);
}

inline unsigned char* WriteMessageBToArray(int nField, const SubMessageB_141211680* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(static_cast<unsigned int>(pValue->nCachedSize), pTarget);
    return pValue->SerializeB(pTarget);
}

struct Message_141211680
{
    void* pVtbl;                                                // 0x00
    Metadata_141211680 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    SubMessageA_141211680* pFirst;                              // 0x18
    SubMessageB_141211680* pSecond;                             // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_141211680* g_0000000141E0FF40;   // 0x0000000141E0FF40
// iblis: differs this is the message's default instance; the field reads need its type

// 0x0000000141211680
unsigned char* Message_141211680::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = WriteMessageAToArray(1, pFirst ? pFirst : g_0000000141E0FF40->pFirst, pTarget);
    if (HasBit(1))
        pTarget = WriteMessageBToArray(2, pSecond ? pSecond : g_0000000141E0FF40->pSecond, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
