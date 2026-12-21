// 0x0000000141298910  Writes the message's repeated sub-message field 1, its extensions in [100, 10000) and any unknown fields.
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

struct Sub_141298910;

struct Node_141298910
{
    void* p0;
    void* p8;
};

struct Metadata_141298910
{
    Node_141298910* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct RepeatedPtrFieldBase
{
    void* pArena;        // 0x00
    void** ppElements;   // 0x08
    int nSize;           // 0x10
    int nTotalSize;      // 0x14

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

unsigned char* sub_0000000141199A20(int nField, const Sub_141298910& tMessage, unsigned char* pTarget);   // 0x0000000141199A20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct ExtensionSet_141298910
{
    char aData[0x28];

    unsigned char* Serialize(int nStart, int nEnd, unsigned char* pTarget) const;   // 0x0000000140AB2E30
};

struct Message_141298910
{
    void* pVtbl;
    ExtensionSet_141298910 tExtensions;      // 0x08
    Metadata_141298910 tMetadata;            // 0x30
    RepeatedPtrField<Sub_141298910> tItems;  // 0x38

    const Metadata_141298910& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141298910& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141298910
unsigned char* Message_141298910::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_0000000141199A20(1, items(i), pTarget);
    pTarget = tExtensions.Serialize(100, 10000, pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
