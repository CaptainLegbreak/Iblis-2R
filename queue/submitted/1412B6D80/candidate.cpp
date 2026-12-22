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

struct Sub_1412B6D80;

struct Node_1412B6D80
{
    void* p0;
    void* p8;
};

struct Metadata_1412B6D80
{
    Node_1412B6D80* pNode;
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

unsigned char* sub_00000001412B7020(const void* pUnused, const Sub_1412B6D80& tMessage, unsigned char* pTarget);   // 0x00000001412B7020


struct Message_1412B6D80
{
    void* pVtbl;
    Metadata_1412B6D80 tMetadata;                // 0x08
    unsigned int nHasBits;               // 0x10
    RepeatedPtrField<Sub_1412B6D80> tItems;      // 0x18

    const Metadata_1412B6D80& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1412B6D80& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412B6D80
unsigned char* Message_1412B6D80::Serialize(unsigned char* pTarget)
{
    unsigned char* pCursor = pTarget;
    for (int i = 0; i < items_size(); i++)
        pCursor = sub_00000001412B7020(nullptr, items(i), pCursor);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pCursor);
    return pCursor;
}
