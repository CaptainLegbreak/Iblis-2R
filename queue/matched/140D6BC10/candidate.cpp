// Writes three optional sub-message fields (the second inlined), then any unknown fields.
struct Node_140D6BC10
{
    void* p0;
    void* p8;
};

struct Metadata_140D6BC10
{
    Node_140D6BC10* pNode;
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

struct IMessage;

unsigned char* sub_00000001407131E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407131E0
unsigned char* sub_00000001407252D0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407252D0

struct SubMessage_14075BEE0
{
    void* pVtbl;            // 0x00
    void* pMetadata;        // 0x08
    unsigned int nHasBits;  // 0x10
    unsigned int nCachedSize;   // 0x14

    int GetCachedSize() const
    {
        return nCachedSize;
    }

    unsigned char* Serialize(unsigned char* pTarget) const;   // 0x000000014075BEE0
};

inline unsigned char* WriteTagToArray(int nField, int nType, unsigned char* pTarget)
{
    return WriteVarint32ToArray((unsigned int)((nField << 3) | nType), pTarget);
}

inline unsigned char* WriteMessageNoVirtualToArray(int nField, const SubMessage_14075BEE0& tMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(nField, 2, pTarget);
    pTarget = WriteVarint32ToArray(tMessage.GetCachedSize(), pTarget);
    return tMessage.Serialize(pTarget);
}

struct sub_0000000140D6B590_Object;
extern sub_0000000140D6B590_Object* g_0000000141DEB890;   // 0x0000000141DEB890

struct sub_0000000140D6B590_Object
{
    void* pVtbl;                                                  // 0x00
    Metadata_140D6BC10 tMetadata;                                 // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                                              // 0x14
    IMessage* pFirst;                 // 0x18
    SubMessage_14075BEE0* pSecond;    // 0x20
    IMessage* pThird;                 // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000140D6BC10
unsigned char* sub_0000000140D6B590_Object::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001407131E0(1, pFirst ? pFirst : g_0000000141DEB890->pFirst, pTarget);
    if (HasBit(1))
        pTarget = WriteMessageNoVirtualToArray(2, pSecond ? *pSecond : *g_0000000141DEB890->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001407252D0(3, pThird ? pThird : g_0000000141DEB890->pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
