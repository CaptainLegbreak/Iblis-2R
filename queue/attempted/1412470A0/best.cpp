// Writes the message's optional field and its repeated field, then any unknown fields it carries.
struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct Node_1412470A0
{
    void* p0;
    void* p8;
};

struct Metadata_1412470A0
{
    Node_1412470A0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Sub_1412470A0;

struct RepeatedPtrFieldBase
{
    void** ppElements;
    int nSize;
    int nAllocatedSize;
    int nTotalSize;

    int size() const
    {
        return nSize;
    }

    template <typename T>
    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *static_cast<T*>(ppElements[nIndex]);
    }
};

template <typename T>
struct RepeatedPtrField : RepeatedPtrFieldBase
{
    const T& Get(int nIndex) const
    {
        return RepeatedPtrFieldBase::Get<T>(nIndex);
    }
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

inline unsigned char* WriteTagToArray(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < (1 << 7))
    {
        pTarget[0] = static_cast<unsigned char>(nValue);
        return pTarget + 1;
    }
    else if (nValue < (1 << 14))
    {
        pTarget[0] = static_cast<unsigned char>(nValue | 0x80);
        pTarget[1] = static_cast<unsigned char>(nValue >> 7);
        return pTarget + 2;
    }
    else
    {
        return sub_0000000140A6B9B0(nValue, pTarget);
    }
}

static __declspec(noinline) unsigned char* sub_0000000140719C70(int nFieldNumber, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nFieldNumber, int nValue, unsigned char* pTarget)
{
    unsigned char* pValue = WriteTagToArray(static_cast<unsigned int>(nFieldNumber << 3), pTarget);
    return WriteVarint32ToArray(nValue, pValue);
}


static __declspec(noinline) unsigned char* sub_0000000140711FE0(int nFieldNumber, long long nValue, unsigned char* pTarget);

// 0x0000000140711FE0
static unsigned char* sub_0000000140711FE0(int nFieldNumber, long long nValue, unsigned char* pTarget)
{
    unsigned char* pValue = WriteTagToArray(static_cast<unsigned int>(nFieldNumber << 3), pTarget);
    return sub_0000000140A6BAE0(nValue, pValue);
}


struct Sub_1412470A0
{
    void* pVtbl;
    Metadata_1412470A0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int nCachedSize;       // 0x14
    long long nFirst;               // 0x18
    int nSecond;                    // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// LTCG dropped the unread field number: the call site sets no ecx.
static __declspec(noinline) unsigned char* sub_0000000141248D40(int tField, const Sub_1412470A0& tMessage, unsigned char* pTarget);

// 0x0000000141248D40
static unsigned char* sub_0000000141248D40(int tField, const Sub_1412470A0& tMessage, unsigned char* pTarget)
{
    *pTarget++ = 0x12;
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pTarget);
    if (tMessage.HasBit(0))
        pTarget = sub_0000000140711FE0(1, tMessage.nFirst, pTarget);
    if (static_cast<unsigned char>(tMessage.nHasBits >> 1) & 1)
        pTarget = sub_0000000140719C70(2, tMessage.nSecond, pTarget);
    if (tMessage.tMetadata.HasFields())
        return tMessage.tMetadata.Get(pTarget);
    return pTarget;
}

struct Message_1412470A0
{
    void* pVtbl;
    Metadata_1412470A0 tMetadata;   // 0x08
    unsigned int nHasBits;   // 0x10
    long long nValue;   // 0x18
    RepeatedPtrField<Sub_1412470A0> tItems;   // 0x20

    bool has_value() const
    {
        return (nHasBits & 1) != 0;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412470A0
unsigned char* Message_1412470A0::Serialize(unsigned char* pTarget)
{
    if (has_value())
        pTarget = sub_0000000140711FE0(1, nValue, pTarget);
    for (int i = 0; i < tItems.size(); i++)
        pTarget = sub_0000000141248D40(i, tItems.Get(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
