// Writes optional sub-message (field 1), repeated sub-message (field 2), optional uint32 (field 3), then unknown fields.
struct IMessage;

struct Node_1412AE940
{
    void* p0;
    void* p8;
};

struct Metadata_1412AE940
{
    Node_1412AE940* pNode;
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

struct Message_1412AE940
{
    void* pVtbl;                                                // 0x00
    Metadata_1412AE940 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    IMessage* pFirst;                                           // 0x18
    IMessage** pElements;                                       // 0x20
    int nCount;                                                 // 0x28
    int nTotalSize;                                             // 0x2C
    void* pArena;                                               // 0x30
    unsigned int nThird;                                        // 0x38

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_1412AE940* g_0000000141E104C8;   // 0x0000000141E104C8
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E480
unsigned char* sub_00000001412AF580(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001412AF580

// 0x00000001412AE940
unsigned char* Message_1412AE940::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E480(1, pFirst ? pFirst : g_0000000141E104C8->pFirst, pTarget);
    for (int i = 0; i < nCount; ++i)
        pTarget = sub_00000001412AF580(2, pElements[i], pTarget);
    if (HasBit(2))
    {
        *pTarget++ = 0x18;
        pTarget = WriteVarint32ToArray(nThird, pTarget);
    }
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
