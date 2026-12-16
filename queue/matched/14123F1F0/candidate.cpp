// Writes every element of the message's repeated sub-message field 1, then any unknown fields it carries.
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

struct Sub_14123F1F0;

struct Node_14123F1F0
{
    void* p0;
    void* p8;
};

struct Metadata_14123F1F0
{
    Node_14123F1F0* pNode;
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

unsigned char* sub_0000000141243DE0(int nField, const Sub_14123F1F0& tMessage, unsigned char* pTarget);   // 0x0000000141243DE0

unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140A6BAE0

inline unsigned char* WriteUInt64ToArray(unsigned long long nValue, unsigned char* pTarget)
{
    *pTarget++ = 0x10;
    return sub_0000000140A6BAE0(nValue, pTarget);
}

struct Message_14123F1F0
{
    void* pVtbl;
    Metadata_14123F1F0 tMetadata;                // 0x08
    unsigned int nHasBits;               // 0x10
    RepeatedPtrField<Sub_14123F1F0> tItems;      // 0x18
    unsigned long long nValue;           // 0x30

    const Metadata_14123F1F0& unknown_fields() const
    {
        return tMetadata;
    }

    bool has_value() const
    {
        return ((nHasBits >> 1) & 1) != 0;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_14123F1F0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014123F1F0
unsigned char* Message_14123F1F0::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_0000000141243DE0(1, items(i), pTarget);
    if (has_value())
    {
        pTarget = WriteUInt64ToArray(nValue, pTarget);
    }
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
