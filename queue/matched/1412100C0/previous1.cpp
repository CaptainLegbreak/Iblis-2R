// Writes every element of the message's repeated sub-message field 2 (cached size inlined), then any unknown fields it carries.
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

struct Node_1412100C0
{
    void* p0;
    void* p8;
};

struct Metadata_1412100C0
{
    Node_1412100C0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct RepeatedPtrFieldBase
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocatedSize;  // 0x0C
    int nTotalSize;      // 0x10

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

struct Sub_1412100C0
{
    void* pVtbl;
    void* p8;
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14

    int GetCachedSize() const
    {
        return nCachedSize;
    }

    unsigned char* Serialize(unsigned char* pTarget) const;   // 0x000000014117BA70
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

inline unsigned char* WriteTagToArray(int nField, int nType, unsigned char* pTarget)
{
    return WriteVarint32ToArray(static_cast<unsigned int>((nField << 3) | nType), pTarget);
}

inline unsigned char* WriteMessageToArray(int nField, const Sub_1412100C0& tValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(nField, 2, pTarget);
    pTarget = WriteVarint32ToArray(static_cast<unsigned int>(tValue.GetCachedSize()), pTarget);
    return tValue.Serialize(pTarget);
}

struct Message_1412100C0
{
    void* pVtbl;
    Metadata_1412100C0 tMetadata;                // 0x08
    unsigned int nHasBits;               // 0x10
    RepeatedPtrField<Sub_1412100C0> tItems;      // 0x18

    const Metadata_1412100C0& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1412100C0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412100C0
unsigned char* Message_1412100C0::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = WriteMessageToArray(2, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
