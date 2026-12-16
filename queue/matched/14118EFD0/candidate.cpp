// Writes a length-delimited sub-message with two fixed64 fields, its serializer inlined.
struct Node_14118EFD0
{
    void* p0;
    void* p8;
};

struct Metadata_14118EFD0
{
    Node_14118EFD0* pNode;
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

inline unsigned char* WriteLittleEndian64ToArray(unsigned long long nValue, unsigned char* pTarget)
{
    unsigned int nPart0 = static_cast<unsigned int>(nValue);
    unsigned int nPart1 = static_cast<unsigned int>(nValue >> 32);
    pTarget[0] = static_cast<unsigned char>(nPart0);
    pTarget[1] = static_cast<unsigned char>(nPart0 >> 8);
    pTarget[2] = static_cast<unsigned char>(nPart0 >> 16);
    pTarget[3] = static_cast<unsigned char>(nPart0 >> 24);
    pTarget[4] = static_cast<unsigned char>(nPart1);
    pTarget[5] = static_cast<unsigned char>(nPart1 >> 8);
    pTarget[6] = static_cast<unsigned char>(nPart1 >> 16);
    pTarget[7] = static_cast<unsigned char>(nPart1 >> 24);
    return pTarget + sizeof(nValue);
}

static __declspec(noinline) unsigned char* sub_0000000140A6C790(int nField, unsigned long long nValue, unsigned char* pTarget);

// 0x0000000140A6C790
static unsigned char* sub_0000000140A6C790(int nField, unsigned long long nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteLittleEndian64ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 1), pTarget));
}

struct Message_14118EFD0
{
    void* pVtbl;                        // 0x00
    Metadata_14118EFD0 tMetadata;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                    // 0x14
    unsigned long long nFirst;          // 0x18
    unsigned long long nSecond;         // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nFirstByte & 1)
            pTarget = sub_0000000140A6C790(1, nFirst, pTarget);
        if (HasBit(1))
            pTarget = sub_0000000140A6C790(2, nSecond, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// 0x000000014118EFD0
unsigned char* sub_000000014118EFD0(int nField, const Message_14118EFD0& tMessage, unsigned char* pTarget)
{
    return tMessage.Serialize(WriteVarint32ToArray(tMessage.nCachedSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget)));
}
