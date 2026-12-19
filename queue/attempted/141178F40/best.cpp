// Writes a message: fixed32 fields 2, 3 and 4, repeated sub-messages 7, 9 and 11 (11 written
// inline), fixed32 field 12, then any unknown fields.
struct Node_141178F40
{
    void* p0;
    void* p8;
};

struct Metadata_141178F40
{
    Node_141178F40* pNode;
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

// WriteFixed32ToArray (middleware), defined here as LTCG saw it: its caller keeps a value in a volatile register across it.
static __declspec(noinline) unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);

// 0x0000000140A6C720
static unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteLittleEndian32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 5), pTarget));
}

static __forceinline unsigned char* WriteFixed32Inline_141178F40(int nField, unsigned int nValue, unsigned char* pTarget)
{
    return WriteLittleEndian32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 5), pTarget));
}

struct Child_141178F40
{
    void* pVtbl;
    Metadata_141178F40 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    unsigned int nField1;           // 0x18
    unsigned int nField2;           // 0x1C

    bool HasBit(int n) const
    {
        return (nHasBits >> n) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nFirstByte & 1)
            pTarget = sub_0000000140A6C720(1, nField1, pTarget);
        if (HasBit(1))
            pTarget = sub_0000000140A6C720(2, nField2, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

unsigned char* sub_000000014118E7D0(int nField, const Child_141178F40& tMessage, unsigned char* pTarget);

struct Repeated_141178F40
{
    Child_141178F40** ppData;
    int nSize;
    int nTotal;
    void* pArena;
};

struct Message_141178F40
{
    void* pVtbl;
    Metadata_141178F40 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    unsigned int nField2;           // 0x18
    unsigned int nField3;           // 0x1C
    Repeated_141178F40 tField7;     // 0x20
    Repeated_141178F40 tField9;     // 0x38
    unsigned int nField4;           // 0x50
    unsigned int nField12;          // 0x54
    Repeated_141178F40 tField11;    // 0x58

    bool HasBit(int n) const
    {
        return (nHasBits >> n) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget) const;
};

// 0x0000000141178F40
unsigned char* Message_141178F40::Serialize(unsigned char* pTarget) const
{
    if (nFirstByte & 1)
        pTarget = sub_0000000140A6C720(2, nField2, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140A6C720(3, nField3, pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140A6C720(4, nField4, pTarget);
    for (int i = 0; i < tField7.nSize; ++i)
        pTarget = sub_000000014118E7D0(7, *tField7.ppData[i], pTarget);
    for (int i = 0; i < tField9.nSize; ++i)
        pTarget = sub_000000014118E7D0(9, *tField9.ppData[i], pTarget);
    for (int i = 0; i < tField11.nSize; ++i)
    {
        const Child_141178F40& tChild = *tField11.ppData[i];
        pTarget = WriteTagToArray(0x5A, pTarget);
        pTarget = WriteVarint32ToArray(tChild.nCachedSize, pTarget);
        pTarget = tChild.Serialize(pTarget);
    }
    if (HasBit(6))
        pTarget = WriteFixed32Inline_141178F40(12, nField12, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
