// 0x0000000141220450  Writes every element of the message's repeated sub-message field 2, then any unknown fields it carries.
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

struct Sub_141220450;

struct Node_141220450
{
    void* p0;
    void* p8;
};

struct Metadata_141220450
{
    Node_141220450* pNode;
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

unsigned char* sub_00000001411967E0(int nField, const Sub_141220450& tMessage, unsigned char* pTarget);   // 0x00000001411967E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_141220450
{
    void* pVtbl;
    Metadata_141220450 tMetadata;       // 0x08
    RepeatedPtrField<Sub_141220450> tItems;  // 0x10

    const Metadata_141220450& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_141220450& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141220450
unsigned char* Message_141220450::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_00000001411967E0(2, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
