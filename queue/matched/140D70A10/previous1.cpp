// Writes the message's three sub-message fields when they are set, then any unknown fields it carries.
struct Node_140D70A10
{
    void* p0;
    void* p8;
};

struct Metadata_140D70A10
{
    Node_140D70A10* pNode;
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

struct IMessage;

struct SubMessage_14075BEE0
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14

    unsigned char* Serialize(unsigned char* pTarget);   // 0x000000014075BEE0
};

inline unsigned char* WriteMessageToArray(int nField, SubMessage_14075BEE0* pMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pMessage->nCachedSize, pTarget);
    return pMessage->Serialize(pTarget);
}

unsigned char* sub_00000001407131E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407131E0
unsigned char* sub_00000001407252D0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407252D0

struct Message_140D70A10
{
    void* pVtbl;                            // 0x00
    Metadata_140D70A10 tMetadata;           // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                        // 0x14
    IMessage* pField1;   // 0x18
    SubMessage_14075BEE0* pField2;   // 0x20
    IMessage* pField3;   // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_140D70A10* g_0000000141DEB8B8;   // 0x0000000141DEB8B8
// iblis: differs this is the message's default instance; the field reads need its type

// 0x0000000140D70A10
unsigned char* Message_140D70A10::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001407131E0(1, pField1 ? pField1 : g_0000000141DEB8B8->pField1, pTarget);
    if (HasBit(1))
        pTarget = WriteMessageToArray(2, pField2 ? pField2 : g_0000000141DEB8B8->pField2, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001407252D0(3, pField3 ? pField3 : g_0000000141DEB8B8->pField3, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
