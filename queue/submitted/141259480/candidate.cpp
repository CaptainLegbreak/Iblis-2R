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

struct Sub_141259480;

struct Node_141259480
{
    void* p0;
    void* p8;
};

struct Metadata_141259480
{
    Node_141259480* pNode;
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

unsigned char* sub_000000014125CFE0(const void* pUnused, const Sub_141259480& tMessage, unsigned char* pTarget);   // 0x000000014125CFE0


struct Message_141259480
{
    void* pVtbl;
    Metadata_141259480 tMetadata;                // 0x08
    unsigned int nHasBits;               // 0x10
    RepeatedPtrField<Sub_141259480> tItems;      // 0x18

    const Metadata_141259480& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141259480& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141259480
unsigned char* Message_141259480::Serialize(unsigned char* pTarget)
{
    unsigned char* pCursor = pTarget;
    for (int i = 0; i < items_size(); i++)
        pCursor = sub_000000014125CFE0(nullptr, items(i), pCursor);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pCursor);
    return pCursor;
}
