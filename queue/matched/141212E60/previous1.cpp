// Writes the message's two optional sub-message fields, then any unknown fields it carries.
struct Node_141212E60
{
    void* p0;
    void* p8;
};

struct Metadata_141212E60
{
    Node_141212E60* pNode;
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

struct Sub_141212E60
{
    void* pVtbl;                // 0x00
    void* pMetadata;            // 0x08
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14

    unsigned char* Serialize(unsigned char* pTarget) const;   // 0x00000001411886D0
};

inline unsigned char* WriteMessageToArray(int nField, const Sub_141212E60& tMessage, unsigned char* pTarget)
{
    *pTarget++ = static_cast<unsigned char>((nField << 3) | 2);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}

struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

unsigned char* sub_000000014118F1C0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118F1C0

struct Message_141212E60;
extern Message_141212E60* g_0000000141E0FE70;   // 0x0000000141E0FE70
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141212E60
{
    void* pVtbl;
    Metadata_141212E60 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    Sub_141212E60* pFirst;                  // 0x18
    IMessage* pSecond;                 // 0x20

    bool HasBit(int n) const
    {
        return (nHasBits >> n) & 1;
    }

    const Sub_141212E60& first() const
    {
        return pFirst ? *pFirst : *g_0000000141E0FE70->pFirst;
    }

    const IMessage& second() const
    {
        return pSecond ? *pSecond : *g_0000000141E0FE70->pSecond;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141212E60
unsigned char* Message_141212E60::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = WriteMessageToArray(1, first(), pTarget);
    if (HasBit(1))
        pTarget = sub_000000014118F1C0(2, const_cast<IMessage*>(&second()), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
