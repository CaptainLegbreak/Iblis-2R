// Writes a length-delimited sub-message holding two optional message fields (the serializer of 0x1411C6090
// inlined): tag, cached size, the set fields (falling back to the default instance's), then any unknown fields.
struct Node_14129EFA0
{
    void* p0;
    void* p8;
};

struct Metadata_14129EFA0
{
    Node_14129EFA0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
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

struct Message_14118EFD0;
unsigned char* sub_000000014118EFD0(int nField, const Message_14118EFD0& tMessage, unsigned char* pTarget);   // 0x000000014118EFD0

struct Message_1411C6090
{
    void* pVtbl;                            // 0x00
    Metadata_14129EFA0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Message_14118EFD0* pFirst;              // 0x18
    Message_14118EFD0* pSecond;             // 0x20

    const Message_14118EFD0& first() const;
    const Message_14118EFD0& second() const;
    unsigned char* Serialize(unsigned char* pTarget);
};
extern Message_1411C6090* g_0000000141E0FB78;   // 0x0000000141E0FB78
// iblis: differs this is the message's default instance; the field reads need its type

inline const Message_14118EFD0& Message_1411C6090::first() const
{
    return pFirst != nullptr ? *pFirst : *g_0000000141E0FB78->pFirst;
}

inline const Message_14118EFD0& Message_1411C6090::second() const
{
    return pSecond != nullptr ? *pSecond : *g_0000000141E0FB78->pSecond;
}

inline unsigned char* Message_1411C6090::Serialize(unsigned char* pTarget)
{
        if (*(unsigned char*)&nHasBits & 1)
        {
            pTarget = sub_000000014118EFD0(1, first(), pTarget);
        }
        if ((unsigned char)(nHasBits >> 1) & 1)
        {
            pTarget = sub_000000014118EFD0(2, second(), pTarget);
        }
        if (tMetadata.pNode && tMetadata.pNode->p8)
            return tMetadata.Get(pTarget);
        return pTarget;
    }


// 0x000000014129EFA0
unsigned char* sub_000000014129EFA0(int nField, Message_1411C6090& tMessage, unsigned char* pTarget)
{
    return tMessage.Serialize(WriteVarint32ToArray(tMessage.nCachedSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget)));
}
