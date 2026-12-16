// Writes the message's optional string field 1 and repeated sub-message field 2, then any unknown fields it carries.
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

struct Sub_141245A70;

struct Node_141245A70
{
    void* p0;
    void* p8;
};

struct Metadata_141245A70
{
    Node_141245A70* pNode;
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

unsigned char* sub_0000000141243DE0(int nField, const Sub_141245A70& tMessage, unsigned char* pTarget);   // 0x0000000141243DE0

unsigned char* sub_0000000140711FE0(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140711FE0
// iblis: differs other verified callers declare their own target type

struct Message_141245A70
{
    void* pVtbl;
    Metadata_141245A70 tMetadata;                // 0x08
    unsigned int nHasBits;               // 0x10
    void* pName;                         // 0x18
    RepeatedPtrField<Sub_141245A70> tItems;      // 0x20
    

    const Metadata_141245A70& unknown_fields() const
    {
        return tMetadata;
    }

    bool has_name() const
    {
        return (nHasBits & 1) != 0;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141245A70& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141245A70
unsigned char* Message_141245A70::Serialize(unsigned char* pTarget)
{
    if (has_name())
        pTarget = sub_0000000140711FE0(1, pName, pTarget);
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_0000000141243DE0(2, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
