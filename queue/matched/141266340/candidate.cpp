// Writes the message's two sub-message fields when set, every element of its repeated sub-message field 5, then any unknown fields.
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

struct IMessage;
struct Sub_141266340;

struct Node_141266340
{
    void* p0;
    void* p8;
};

struct Metadata_141266340
{
    Node_141266340* pNode;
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

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60
unsigned char* sub_00000001411F80B0(int nField, const Sub_141266340& tMessage, unsigned char* pTarget);   // 0x00000001411F80B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_141266340
{
    void* pVtbl;
    Metadata_141266340 tMetadata;              // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                        // 0x14
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
    RepeatedPtrField<Sub_141266340> tItems;    // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    IMessage* first() const;
    IMessage* second() const;

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141266340& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_141266340* g_0000000141E10200;   // 0x0000000141E10200
// iblis: differs this is the message's default instance; the field reads need its type

inline IMessage* Message_141266340::first() const
{
    return pFirst ? pFirst : g_0000000141E10200->pFirst;
}

inline IMessage* Message_141266340::second() const
{
    return pSecond ? pSecond : g_0000000141E10200->pSecond;
}

// 0x0000000141266340
unsigned char* Message_141266340::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E0E0(1, first(), pTarget);
    if (HasBit(1))
        pTarget = sub_00000001411ADA60(3, second(), pTarget);
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_00000001411F80B0(5, items(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
