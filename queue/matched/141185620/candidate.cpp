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

struct Node_141185620
{
    void* p0;
    void* p8;
};

struct Metadata_141185620
{
    Node_141185620* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Sub_141185620;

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

struct IMessage;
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

// Writes a protobuf varint field: the tag (field number << 3, wire type 0) and then the value, both as varints.


inline unsigned char* WriteTagToArray_140719C70(unsigned int nValue, unsigned char* pTarget)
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
    unsigned char* pValue = WriteTagToArray_140719C70(static_cast<unsigned int>(nFieldNumber << 3), pTarget);
    return WriteVarint32ToArray(nValue, pValue);
}

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0

struct Message_141185620
{
    void* pVtbl;
    Metadata_141185620 tMetadata;   // 0x08
    unsigned int nHasBits;   // 0x10
    RepeatedPtrField<Sub_141185620> tItems;   // 0x18
    int nValue;   // 0x30

    bool has_value() const
    {
        return (nHasBits & 1) != 0;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141185620
unsigned char* Message_141185620::Serialize(unsigned char* pTarget)
{
    if (has_value())
        pTarget = sub_0000000140719C70(3, nValue, pTarget);
    for (int i = 0; i < tItems.size(); i++)
        pTarget = sub_000000014118E0E0(4, (IMessage*)&tItems.Get(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
