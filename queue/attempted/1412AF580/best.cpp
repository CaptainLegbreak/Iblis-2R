// Writes a sub-message as field 2; LTCG propagated the constant field number and inlined the message's serializer.
struct IMessage;

struct Node_1412AF580
{
    void* p0;
    void* p8;
};

struct Metadata_1412AF580
{
    Node_1412AF580* pNode;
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

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
unsigned char* sub_0000000141196B40(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141196B40

struct Message_1412AF580;
extern Message_1412AF580* g_0000000141E0F950;   // 0x0000000141E0F950
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1412AF580
{
    void* pVtbl;                    // 0x00
    Metadata_1412AF580 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    IMessage* pSub;                 // 0x18
    IMessage** ppItems;             // 0x20
    int nItems;                     // 0x28

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nFirstByte & 1)
            pTarget = sub_000000014118EFD0(1, pSub ? pSub : g_0000000141E0F950->pSub, pTarget);
        for (int i = 0; i < nItems; ++i)
            pTarget = sub_0000000141196B40(2, ppItems[i], pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// 0x00000001412AF580
unsigned char* sub_00000001412AF580(int nField, const Message_1412AF580& tMessage, unsigned char* pTarget)
// iblis: differs LTCG propagated the constant field number 2, so nField is never read
{
    *pTarget++ = static_cast<unsigned char>((2 << 3) | 2);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}
