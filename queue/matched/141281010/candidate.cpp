// Writes whichever of the message's oneof fields is set (64-bit 1 or int32 2), then any unknown fields.
struct Node_141281010
{
    void* p0;
    void* p8;
};

struct Metadata_141281010
{
    Node_141281010* pNode;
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

// WriteInt32ToArray, defined here as LTCG saw it: its caller keeps a value in a volatile register across it.
static __declspec(noinline) unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct IMessage;

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs a field writer: it takes the field number, the value and the output position, and returns the new position

struct Message_141281010
{
    void* pVtbl;
    Metadata_141281010 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    union
    {
        int nValue;
        unsigned long long nValue64;
        IMessage* pMessage;
    } tValue;                      // 0x18
    int nCase;                      // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141281010
unsigned char* Message_141281010::Serialize(unsigned char* pTarget)
{
    if (nCase == 1)
        pTarget = sub_0000000140713C40(1, tValue.nValue64, pTarget);
    if (nCase == 2)
        pTarget = sub_0000000140719C70(2, tValue.nValue, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
