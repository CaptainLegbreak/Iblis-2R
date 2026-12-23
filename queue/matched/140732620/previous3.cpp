// Writes the message's optional sub-message fields 1 and 4, uint32 field 2 and string field 3, then any unknown fields.
#include <cstring>

struct Node_140732620
{
    void* p0;
    void* p8;
};

struct Metadata_140732620
{
    Node_140732620* pNode;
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

struct IMessage;

unsigned char* sub_00000001407131E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407131E0
unsigned char* sub_00000001407252D0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407252D0

struct sub_0000000140731C40_Object;
extern sub_0000000140731C40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141DDCDC8
// iblis: differs this is the message's default instance; the field reads need its type

struct sub_0000000140731C40_Object
{
    void* pVtbl;                                                  // 0x00
    Metadata_140732620 tMetadata;                                 // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                                              // 0x14
    IMessage* pFirst;   // 0x18
    String_140713C40* pThird;   // 0x20
    IMessage* pFourth;   // 0x28
    int nSecond;   // 0x30

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000140732620
unsigned char* sub_0000000140731C40_Object::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001407131E0(1, pFirst ? pFirst : ItemChronicleAdded_default_instance_->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140719C70(2, nSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140713C40(3, pThird, pTarget);
    if (HasBit(3))
        pTarget = sub_00000001407252D0(4, pFourth ? pFourth : ItemChronicleAdded_default_instance_->pFourth, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
