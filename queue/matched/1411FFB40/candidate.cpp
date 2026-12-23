// Writes optional sub-message, inlined length-delimited sub-message, and string fields, then unknown fields.
struct IMessage;

struct Node_1411FFB40
{
    void* p0;
    void* p8;
};

struct Metadata_1411FFB40
{
    Node_1411FFB40* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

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

struct Child_1411FFB40
{
    char unk0x00[0x14];
    unsigned int nCachedSize;               // 0x14
};

struct String_140713C40
{
    const char* pData;
    int nSize;
};

unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget);           // 0x000000014118E480
unsigned char* SerializeWithCachedSizesToArray(Child_1411FFB40* pMessage, unsigned char* pTarget);                // 0x0000000141203BD0
unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs returns unsigned char* target pointer in protobuf serializer

inline unsigned char* WriteMessageNoVirtualToArray(int nField, Child_1411FFB40* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pValue->nCachedSize, pTarget);
    return SerializeWithCachedSizesToArray(pValue, pTarget);
}

struct Deletable_00000001411FEE30
{
    void* pVtbl;                                                // 0x00
    Metadata_1411FFB40 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    Child_1411FFB40* pSecond;                                   // 0x20
    String_140713C40* pThird;                                   // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Deletable_00000001411FEE30* WhisperNotification_default_instance_;   // 0x0000000141E0FE10
// iblis: differs this is the message's default instance; the field reads need its type

// 0x00000001411FFB40
unsigned char* Deletable_00000001411FEE30::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E480(1, pFirst ? pFirst : WhisperNotification_default_instance_->pFirst, pTarget);
    if (HasBit(1))
        pTarget = WriteMessageNoVirtualToArray(2, pSecond ? pSecond : WhisperNotification_default_instance_->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140713C40(3, pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
