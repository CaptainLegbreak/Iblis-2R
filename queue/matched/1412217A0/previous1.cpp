// Writes the sub-message field 1 and the int32 field 2 when set, then any unknown fields.
struct Node_1412217A0
{
    void* p0;
    void* p8;
};

struct Metadata_1412217A0
{
    Node_1412217A0* pNode;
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

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_1412217A0;
extern Message_1412217A0* g_0000000141E0FF88;   // 0x0000000141E0FF88
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1412217A0
{
    void* pVtbl;
    Metadata_1412217A0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    IMessage* pSub;                 // 0x18
    int nValue;                     // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    IMessage* sub() const
    {
        return pSub ? pSub : g_0000000141E0FF88->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412217A0
unsigned char* Message_1412217A0::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = sub_000000014118EFD0(1, sub(), pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140719C70(2, nValue, pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
