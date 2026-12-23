// Writes a sub-message as field 2; LTCG propagated the constant field number and inlined the message's serializer.
struct Node_141196B40
{
    void* p0;
    void* p8;
};

struct Metadata_141196B40
{
    Node_141196B40* pNode;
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

// The 64-bit varint writer (middleware), defined here as LTCG saw it: callers keep values in r11 across it.
static __declspec(noinline) unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget)
{
    unsigned int nPart0 = static_cast<unsigned int>(nValue);
    unsigned int nPart1 = static_cast<unsigned int>(nValue >> 28);
    unsigned int nPart2 = static_cast<unsigned int>(nValue >> 56);
    int nSize;

    if (nPart2 == 0)
    {
        if (nPart1 == 0)
        {
            if (nPart0 < (1 << 14))
            {
                if (nPart0 < (1 << 7)) { nSize = 1; goto size1; }
                else { nSize = 2; goto size2; }
            }
            else
            {
                if (nPart0 < (1 << 21)) { nSize = 3; goto size3; }
                else { nSize = 4; goto size4; }
            }
        }
        else
        {
            if (nPart1 < (1 << 14))
            {
                if (nPart1 < (1 << 7)) { nSize = 5; goto size5; }
                else { nSize = 6; goto size6; }
            }
            else
            {
                if (nPart1 < (1 << 21)) { nSize = 7; goto size7; }
                else { nSize = 8; goto size8; }
            }
        }
    }
    else
    {
        if (nPart2 < (1 << 7)) { nSize = 9; goto size9; }
        else { nSize = 10; goto size10; }
    }

size10: pTarget[9] = static_cast<unsigned char>((nPart2 >> 7) | 0x80);
size9:  pTarget[8] = static_cast<unsigned char>(nPart2 | 0x80);
size8:  pTarget[7] = static_cast<unsigned char>((nPart1 >> 21) | 0x80);
size7:  pTarget[6] = static_cast<unsigned char>((nPart1 >> 14) | 0x80);
size6:  pTarget[5] = static_cast<unsigned char>((nPart1 >> 7) | 0x80);
size5:  pTarget[4] = static_cast<unsigned char>(nPart1 | 0x80);
size4:  pTarget[3] = static_cast<unsigned char>((nPart0 >> 21) | 0x80);
size3:  pTarget[2] = static_cast<unsigned char>((nPart0 >> 14) | 0x80);
size2:  pTarget[1] = static_cast<unsigned char>((nPart0 >> 7) | 0x80);
size1:  pTarget[0] = static_cast<unsigned char>(nPart0 | 0x80);

    pTarget[nSize - 1] &= 0x7F;
    return pTarget + nSize;
}

inline unsigned char* WriteVarint64ToArray(unsigned long long nValue, unsigned char* pTarget)
{
    return sub_0000000140A6BAE0(nValue, pTarget);
}

inline unsigned char* WriteVarint32SignExtendedToArray(int nValue, unsigned char* pTarget)
{
    if (nValue < 0)
        return WriteVarint64ToArray(static_cast<unsigned long long>(nValue), pTarget);
    return WriteVarint32ToArray(static_cast<unsigned int>(nValue), pTarget);
}

inline unsigned char* WriteInt32ToArray(int nField, int nValue, unsigned char* pTarget)
{
    *pTarget++ = static_cast<unsigned char>(nField << 3);
    return WriteVarint32SignExtendedToArray(nValue, pTarget);
}

struct IMessage;

unsigned char* sub_00000001411967E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411967E0

struct Message_141196B40;
extern Message_141196B40* FieldOperation_default_instance_;   // 0x0000000141E0F948
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141196B40
{
    void* pVtbl;                    // 0x00
    Metadata_141196B40 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                // 0x14
    IMessage* pSub;                 // 0x18
    int nValue;                     // 0x20

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        if (nFirstByte & 1)
            pTarget = sub_00000001411967E0(1, pSub ? pSub : FieldOperation_default_instance_->pSub, pTarget);
        if (HasBit(1))
            pTarget = WriteInt32ToArray(2, nValue, pTarget);
        if (tMetadata.HasFields())
            pTarget = tMetadata.Get(pTarget);
        return pTarget;
    }
};

// 0x0000000141196B40
unsigned char* sub_0000000141196B40(int nField, const Message_141196B40& tMessage, unsigned char* pTarget)
// iblis: differs LTCG propagated the constant field number 2, so nField is never read
{
    *pTarget++ = static_cast<unsigned char>((2 << 3) | 2);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    return tMessage.Serialize(pTarget);
}
