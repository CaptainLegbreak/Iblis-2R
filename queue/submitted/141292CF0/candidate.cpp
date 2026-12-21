// Writes the message's sub-message field 1 when set, every value of its repeated varint field 2, then any unknown fields.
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

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries still shape the frame.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct Node_141292CF0
{
    void* p0;
    void* p8;
};

struct Metadata_141292CF0
{
    Node_141292CF0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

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

struct Sub_141292CF0;

unsigned char* sub_0000000141295EE0(void* pUnused, const Sub_141292CF0& tValue, unsigned char* pTarget);   // 0x0000000141295EE0

template <typename T>
struct RepeatedField
{
    T* pElements;   // 0x00
    int nSize;      // 0x08
    int nTotal;     // 0x0C

    int size() const
    {
        return nSize;
    }

    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return pElements[nIndex];
    }
};

inline unsigned char* WriteUInt64ToArray(unsigned long long nValue, unsigned char* pTarget)
{
    *pTarget++ = 0x10;
    return sub_0000000140A6BAE0(nValue, pTarget);
}

struct Message_141292CF0;
extern Message_141292CF0* g_0000000141E103D0;   // 0x0000000141E103D0

struct Message_141292CF0
{
    void* pVtbl;
    Metadata_141292CF0 tMetadata;                  // 0x08
    unsigned int nHasBits;                         // 0x10
    Sub_141292CF0* pSub;                           // 0x18
    RepeatedField<unsigned long long> tValues;     // 0x20

    const Sub_141292CF0& sub() const
    {
        return pSub ? *pSub : *g_0000000141E103D0->pSub;
    }

    int values_size() const
    {
        return tValues.size();
    }

    unsigned long long values(int nIndex) const
    {
        return tValues.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141292CF0
unsigned char* Message_141292CF0::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_0000000141295EE0(this, sub(), pTarget);
    for (int i = 0; i < values_size(); i++)
        pTarget = WriteUInt64ToArray(values(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
