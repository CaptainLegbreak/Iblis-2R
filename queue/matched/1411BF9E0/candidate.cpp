// Writes the message's optional scalar, string and sub-message fields, then any unknown fields it carries.
struct Node_1411BF9E0
{
    void* p0;
    void* p8;
};

struct Metadata_1411BF9E0
{
    Node_1411BF9E0* pNode;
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

static __declspec(noinline) unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct IMessage;

unsigned char* sub_00000001411C24E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411C24E0
unsigned char* sub_0000000140713C40(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_1411BF9E0;
extern Message_1411BF9E0* g_0000000141E0FB48;   // 0x0000000141E0FB48
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411BF9E0
{
    void* pVtbl;                                                // 0x00
    Metadata_1411BF9E0 tMetadata;                                  // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    void* pString;                                              // 0x20
    int nFirstValue;                                            // 0x28
    int nSecondValue;                                           // 0x2C

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const IMessage& first() const
    {
        return pFirst ? *pFirst : *g_0000000141E0FB48->pFirst;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411BF9E0
unsigned char* Message_1411BF9E0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001411C24E0(1, const_cast<IMessage*>(&first()), pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140719C70(2, nFirstValue, pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140713C40(3, pString, pTarget);
    if (HasBit(3))
        pTarget = sub_0000000140719C70(4, nSecondValue, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
