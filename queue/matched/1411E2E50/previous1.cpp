// Writes the message's optional sub-message field 1, then any unknown fields it carries.
struct Node_1411E2E50
{
    void* p0;
    void* p8;
};

struct Metadata_1411E2E50
{
    Node_1411E2E50* pNode;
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

struct Sub_1411E2E50
{
    void* pVtbl;                // 0x00
    void* pMetadata;            // 0x08
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14

    unsigned char* Serialize(unsigned char* pTarget) const;   // 0x00000001411A6180
};

inline unsigned char* WriteMessageToArray(int nField, const Sub_1411E2E50& tMessage, unsigned char* pTarget)
{
    *pTarget++ = static_cast<unsigned char>((nField << 3) | 2);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}

struct Message_1411E2E50;
extern Message_1411E2E50* g_0000000141E0FD20;   // 0x0000000141E0FD20
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411E2E50
{
    void* pVtbl;
    Metadata_1411E2E50 tMetadata;   // 0x08
    unsigned char nHasBits;         // 0x10
    int nCachedSize;                // 0x14
    Sub_1411E2E50* pSub;            // 0x18

    const Sub_1411E2E50& sub() const
    {
        return pSub ? *pSub : *g_0000000141E0FD20->pSub;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411E2E50
unsigned char* Message_1411E2E50::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = WriteMessageToArray(1, sub(), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
