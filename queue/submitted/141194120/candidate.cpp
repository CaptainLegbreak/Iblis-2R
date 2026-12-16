// Writes the message's two optional sub-message fields, then any unknown fields it carries.
struct Node_141194120
{
    void* p0;
    void* p8;
};

struct Metadata_141194120
{
    Node_141194120* pNode;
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

unsigned char* sub_0000000141196360(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141196360

struct Sub_141194120
{
    void* pVtbl;                // 0x00
    void* pMetadata;            // 0x08
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14

    unsigned char* Serialize(unsigned char* pTarget) const;   // 0x00000001411981F0
};

inline unsigned char* WriteMessageToArray(int nField, const Sub_141194120& tMessage, unsigned char* pTarget)
{
    *pTarget++ = static_cast<unsigned char>((nField << 3) | 2);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}

struct Message_141194120;
extern Message_141194120* g_0000000141E0F978;   // 0x0000000141E0F978
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141194120
{
    void* pVtbl;                                                // 0x00
    Metadata_141194120 tMetadata;                                  // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                             // 0x18
    Sub_141194120* pSecond;                                            // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const IMessage& first() const
    {
        return pFirst ? *pFirst : *g_0000000141E0F978->pFirst;
    }

    const Sub_141194120& second() const
    {
        return pSecond ? *pSecond : *g_0000000141E0F978->pSecond;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141194120
unsigned char* Message_141194120::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000141196360(1, const_cast<IMessage*>(&first()), pTarget);
    if (HasBit(1))
        pTarget = WriteMessageToArray(2, second(), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
