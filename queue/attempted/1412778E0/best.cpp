// Writes the message's packed repeated field 1 (tag, cached byte size, each element as a varint), then any unknown fields.
struct Node_1412778E0
{
    void* p0;
    void* p8;
};

struct Metadata_1412778E0
{
    Node_1412778E0* pNode;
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

struct Message_1412778E0
{
    void* pVtbl;
    Metadata_1412778E0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int* pElements;        // 0x18
    int nCount;                     // 0x20
    int nTotal;                     // 0x24
    unsigned int nCachedSize;       // 0x28

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412778E0
unsigned char* Message_1412778E0::Serialize(unsigned char* pTarget)
{
    if (nCount > 0)
    {
        *pTarget++ = 0x0A;
        pTarget = WriteVarint32ToArray(nCachedSize, pTarget);
    }
    for (int i = 0; i < nCount; i++)
        pTarget = WriteVarint32ToArray(pElements[i], pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        return tMetadata.Get(pTarget);
    return pTarget;
}
