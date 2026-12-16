// Writes two sub-message fields and a signed int32 field when set, then any unknown fields.
struct IMessage;

struct Node_1411E6DB0
{
    void* p0;
    void* p8;
};

struct Metadata_1411E6DB0
{
    Node_1411E6DB0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);        // 0x0000000140A6B9B0
unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget);  // 0x0000000140A6BAE0

inline unsigned char* WriteVarint32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = static_cast<unsigned char>(nValue);
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

inline unsigned char* WriteVarint32SignExtendedToArray(int nValue, unsigned char* pTarget)
{
    if (nValue < 0)
        return sub_0000000140A6BAE0(static_cast<unsigned long long>(nValue), pTarget);
    return WriteVarint32ToArray(static_cast<unsigned int>(nValue), pTarget);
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

inline unsigned char* WriteInt32ToArray(int nField, int nValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget);
    return WriteVarint32SignExtendedToArray(nValue, pTarget);
}

struct Message_1411E6DB0
{
    void* pVtbl;                                                // 0x00
    Metadata_1411E6DB0 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    IMessage* pSecond;                                          // 0x20
    int nThird;                                                 // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_1411E6DB0* g_0000000141E0FD60;   // 0x0000000141E0FD60
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60

// 0x00000001411E6DB0
unsigned char* Message_1411E6DB0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E0E0(1, pFirst ? pFirst : g_0000000141E0FD60->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_00000001411ADA60(2, pSecond ? pSecond : g_0000000141E0FD60->pSecond, pTarget);
    if (HasBit(2))
        pTarget = WriteInt32ToArray(3, nThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
