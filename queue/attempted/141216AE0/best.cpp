// Writes a sub-message (field 1), repeated strings (field 2) and a bool (field 3), then any unknown fields.
struct IMessage;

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

template <typename T>
struct RepeatedPtrField
{
    T** ppElements;
    int nSize;
    int nTotalSize;

    int size() const
    {
        return nSize;
    }

    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *ppElements[nIndex];
    }
};

struct Node_141216AE0
{
    void* p0;
    void* p8;
};

struct Metadata_141216AE0
{
    Node_141216AE0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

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

struct String_140713C40
{
    const char* pData;
    int nSize;
};

static __declspec(noinline) unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget);

// 0x0000000140713C40
static unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a string field writer
{
    GOOGLE_DCHECK(pValue->nSize >= 0);
    GOOGLE_DCHECK(pValue->nSize <= 0x7FFFFFFF);
    pTarget = WriteVarint32ToArray(pValue->nSize, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget));
    int nSize = pValue->nSize;
    memcpy(pTarget, pValue->pData, nSize);
    return pTarget + nSize;
}

unsigned char* sub_000000014118EFD0(int nField, const IMessage& tMessage, unsigned char* pTarget);   // 0x000000014118EFD0

inline unsigned char* WriteBoolToArray(int nField, bool bValue, unsigned char* pTarget)
{
    *pTarget++ = static_cast<unsigned char>(nField << 3);
    *pTarget++ = bValue ? 1 : 0;
    return pTarget;
}

struct Message_141216AE0;
extern Message_141216AE0* g_0000000141E0FEA0;   // 0x0000000141E0FEA0
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141216AE0
{
    void* pVtbl;                        // 0x00
    Metadata_141216AE0 tMetadata;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                    // 0x14
    IMessage* pSub;                     // 0x18
    RepeatedPtrField<String_140713C40> tItems;  // 0x20
    char aPad[8];                       // 0x30
    bool bValue;                        // 0x38

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141216AE0
unsigned char* Message_141216AE0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118EFD0(1, pSub ? *pSub : *g_0000000141E0FEA0->pSub, pTarget);
    for (int i = 0; i < tItems.size(); ++i)
        pTarget = sub_0000000140713C40(2, &tItems.Get(i), pTarget);
    if (HasBit(2))
        pTarget = WriteBoolToArray(3, bValue, pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
