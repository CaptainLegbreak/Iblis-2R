// Writes optional sub-message, enum, and inlined length-delimited sub-message fields, then unknown fields.
struct IMessage;

struct Node_14129A1E0
{
    void* p0;
    void* p8;
};

struct Metadata_14129A1E0
{
    Node_14129A1E0* pNode;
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

static __declspec(noinline) unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

struct Child_14129A1E0
{
    char unk0x00[0x3C];
    unsigned int nCachedSize;               // 0x3C
};

unsigned char* sub_000000014129C0B0(Child_14129A1E0* pMessage, unsigned char* pTarget);        // 0x000000014129C0B0

inline unsigned char* WriteMessageNoVirtualToArray(int nField, Child_14129A1E0* pValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(pValue->nCachedSize, pTarget);
    return sub_000000014129C0B0(pValue, pTarget);
}

struct Object_14129A500
{
    void* pVtbl;                                                // 0x00
    Metadata_14129A1E0 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    Child_14129A1E0* pSecond;                                   // 0x20
    int nThird;                                                 // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Object_14129A500* g_0000000141E10438;   // 0x0000000141E10438

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x000000014129A1E0
unsigned char* Object_14129A500::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118EFD0(1, pFirst ? pFirst : g_0000000141E10438->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140719C70(2, nThird, pTarget);
    if (HasBit(2))
        pTarget = WriteMessageNoVirtualToArray(3, pSecond ? pSecond : g_0000000141E10438->pSecond, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
