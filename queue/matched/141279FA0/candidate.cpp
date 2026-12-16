// Writes a length-delimited sub-message: tag, cached size, its repeated sub-message field 1, then any unknown fields.
struct Node_141279FA0
{
    void* p0;
    void* p8;
};

struct Metadata_141279FA0
{
    Node_141279FA0* pNode;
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

struct Sub_141279FA0;
unsigned char* sub_0000000141228220(int nField, const Sub_141279FA0& tMessage, unsigned char* pTarget);   // 0x0000000141228220

struct Message_141279FA0
{
    void* pVtbl;
    Metadata_141279FA0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    RepeatedPtrField<Sub_141279FA0> tItems;   // 0x18

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141279FA0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        for (int i = 0; i < items_size(); i++)
            pTarget = sub_0000000141228220(1, items(i), pTarget);
        if (tMetadata.HasFields())
            return tMetadata.Get(pTarget);
        return pTarget;
    }
};

// 0x0000000141279FA0
unsigned char* sub_0000000141279FA0(int nField, const Message_141279FA0& tMessage, unsigned char* pTarget)
{
    unsigned char* pSize = WriteTagToArray(static_cast<unsigned int>((nField << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(tMessage.nCachedSize, pSize);
    return tMessage.Serialize(pTarget);
}
