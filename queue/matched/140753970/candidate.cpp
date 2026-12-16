// Writes six optional string, int32 and byte fields, then any unknown fields.
struct Node_140753970
{
    void* p0;
    void* p8;
};

struct Metadata_140753970
{
    Node_140753970* pNode;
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

static __declspec(noinline) unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);

// 0x0000000140719C70
static unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

static __declspec(noinline) unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget);

// 0x000000014071CC80
static unsigned char* sub_000000014071CC80(int nField, unsigned char nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteVarint32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>(nField << 3), pTarget));
}

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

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

struct Message_140753970
{
    void* pVtbl;
    Metadata_140753970 tMetadata;
    union { unsigned char nFirstByte; unsigned int nHasBits; };
    int nCachedSize;
    String_140713C40* pField1;
    int nField2;
    int nField4;
    unsigned char nField3;
    unsigned char nField5;
    unsigned char nField6;

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000140753970
unsigned char* Message_140753970::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000140713C40(1, pField1, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140719C70(2, nField2, pTarget);
    if (HasBit(2))
        pTarget = sub_000000014071CC80(3, nField3, pTarget);
    if (HasBit(3))
        pTarget = sub_0000000140719C70(4, nField4, pTarget);
    if (HasBit(4))
        pTarget = sub_000000014071CC80(5, nField5, pTarget);
    if (HasBit(5))
        pTarget = sub_000000014071CC80(6, nField6, pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
