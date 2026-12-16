// Writes the message's sub-message field 1 when set, every element of its repeated sub-message field 2, then any unknown fields.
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
struct Sub_1411953F0;

struct Node_1411953F0
{
    void* p0;
    void* p8;
};

struct Metadata_1411953F0
{
    Node_1411953F0* pNode;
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

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
unsigned char* sub_0000000141196B40(int nField, const Sub_1411953F0& tMessage, unsigned char* pTarget);   // 0x0000000141196B40

struct Object;
struct Message_1411953F0;
extern Object* g_0000000141E0F950;   // 0x0000000141E0F950

struct Message_1411953F0
{
    void* pVtbl;
    Metadata_1411953F0 tMetadata;              // 0x08
    unsigned int nHasBits;                  // 0x10
    IMessage* pField1;                      // 0x18
    RepeatedPtrField<Sub_1411953F0> tItems;    // 0x20

    const Metadata_1411953F0& unknown_fields() const
    {
        return tMetadata;
    }

    bool has_field1() const
    {
        return (nHasBits & 1) != 0;
    }

    IMessage* field1() const
    {
        return pField1 != 0 ? pField1 : reinterpret_cast<const Message_1411953F0*>(g_0000000141E0F950)->pField1;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1411953F0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411953F0
unsigned char* Message_1411953F0::Serialize(unsigned char* pTarget)
{
    if (has_field1())
        pTarget = sub_000000014118EFD0(1, field1(), pTarget);
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_0000000141196B40(2, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
