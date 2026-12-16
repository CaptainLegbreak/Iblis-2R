// WriteMessageNoVirtualToArray with the serializer of a one-fixed32 sub-message inlined.
struct Node_14118E480
{
    void* p0;
    void* p8;
};

struct Metadata_14118E480
{
    Node_14118E480* pNode;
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

inline unsigned char* WriteLittleEndian32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = static_cast<unsigned char>(nValue);
    pTarget[1] = static_cast<unsigned char>(nValue >> 8);
    pTarget[2] = static_cast<unsigned char>(nValue >> 16);
    pTarget[3] = static_cast<unsigned char>(nValue >> 24);
    return pTarget + sizeof(nValue);
}

static __declspec(noinline) unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);

// 0x0000000140A6C720
static unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteLittleEndian32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 5), pTarget));
}

struct IMessage;

struct Sub_14118E480
{
    void* pVtbl;
    Metadata_14118E480 tMetadata;   // 0x08
    unsigned char nHasBits;         // 0x10
    int nCachedSize;                // 0x14
    unsigned int nValue1;           // 0x18

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nHasBits & 1)
            pTarget = sub_0000000140A6C720(1, nValue1, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// 0x000000014118E480
unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget)
{
    const Sub_14118E480* pSub = reinterpret_cast<const Sub_14118E480*>(pMessage);
    pTarget = WriteVarint32ToArray(pSub->nCachedSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget));
    return pSub->Serialize(pTarget);
}
