// Writes the message's optional field and its repeated field, then any unknown fields it carries.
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

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct Node_1411A3750
{
    void* p0;
    void* p8;
};

struct Metadata_1411A3750
{
    Node_1411A3750* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Message_1411ACBE0;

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

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain values

unsigned char* sub_00000001411ACBE0(int nField, const Message_1411ACBE0& tMessage, unsigned char* pTarget);   // 0x00000001411ACBE0

struct Message_1411A3750
{
    void* pVtbl;
    Metadata_1411A3750 tMetadata;   // 0x08
    unsigned int nHasBits;   // 0x10
    unsigned long long nValue;   // 0x18
    RepeatedPtrField<Message_1411ACBE0> tItems;   // 0x20

    bool has_value() const
    {
        return (nHasBits & 1) != 0;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411A3750
unsigned char* Message_1411A3750::Serialize(unsigned char* pTarget)
{
    if (has_value())
        pTarget = sub_0000000140713C40(4, nValue, pTarget);
    for (int i = 0; i < tItems.size(); i++)
        pTarget = sub_00000001411ACBE0(5, tItems.Get(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
