// Writes the message's three sub-message fields when they are set, then any unknown fields it carries.
struct Node_1411FBF30
{
    void* p0;
    void* p8;
};

struct Metadata_1411FBF30
{
    Node_1411FBF30* pNode;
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

struct SubMessage_1411A7350
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14

    unsigned char* Serialize(unsigned char* pTarget);   // 0x00000001411A7350
};

inline unsigned char* WriteMessageToArray(int nField, SubMessage_1411A7350* pMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pMessage->nCachedSize, pTarget);
    return pMessage->Serialize(pTarget);
}

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0

struct Message_1411FBF30
{
    void* pVtbl;                            // 0x00
    Metadata_1411FBF30 tMetadata;           // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                        // 0x14
    IMessage* pField1;   // 0x18
    IMessage* pField2;   // 0x20
    SubMessage_1411A7350* pField3;   // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_1411FBF30* g_0000000141E0FDD0;   // 0x0000000141E0FDD0
// iblis: differs this is the message's default instance; the field reads need its type

// 0x00000001411FBF30
unsigned char* Message_1411FBF30::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E0E0(1, pField1 ? pField1 : g_0000000141E0FDD0->pField1, pTarget);
    if (HasBit(1))
        pTarget = sub_000000014118E0E0(2, pField2 ? pField2 : g_0000000141E0FDD0->pField2, pTarget);
    if (HasBit(2))
        pTarget = WriteMessageToArray(3, pField3 ? pField3 : g_0000000141E0FDD0->pField3, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
