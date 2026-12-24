// Writes optional sub-message, enum, and inlined length-delimited sub-message fields, then unknown fields.
struct IMessage;

struct Node_141215690
{
    void* p0;
    void* p8;
};

struct Metadata_141215690
{
    Node_141215690* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x00000001409F2F90
};

static __declspec(noinline) unsigned char* sub_00000001409F1CA0(unsigned int nValue, unsigned char* pTarget)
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
    return sub_00000001409F1CA0(nValue, pTarget);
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
    return sub_00000001409F1CA0(nTag, pTarget);
}

static __declspec(noinline) unsigned char* sub_00000001406A9F70(int nField, int nValue, unsigned char* pTarget);

// 0x00000001406A9F70
static unsigned char* sub_00000001406A9F70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct Child_141215690
{
    char unk0x00[0x3C];
    unsigned int nCachedSize;               // 0x3C
};

unsigned char* SerializeWithCachedSizesToArray(Child_141215690* pMessage, unsigned char* pTarget);        // 0x0000000141217560

inline unsigned char* WriteMessageNoVirtualToArray(int nField, Child_141215690* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pValue->nCachedSize, pTarget);
    return SerializeWithCachedSizesToArray(pValue, pTarget);
}

struct Object_1412159B0
{
    void* pVtbl;                                                // 0x00
    Metadata_141215690 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    Child_141215690* pSecond;                                   // 0x20
    int nThird;                                                 // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Object_1412159B0* ChannelDescription_default_instance_;   // 0x0000000141D211F0

unsigned char* sub_000000014110AA20(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014110AA20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000141215690
unsigned char* Object_1412159B0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014110AA20(1, pFirst ? pFirst : ChannelDescription_default_instance_->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_00000001406A9F70(2, nThird, pTarget);
    if (HasBit(2))
        pTarget = WriteMessageNoVirtualToArray(3, pSecond ? pSecond : ChannelDescription_default_instance_->pSecond, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
