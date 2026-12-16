// Writes the message's two repeated sub-message fields, then any unknown fields it carries.
struct Node_1411C3980
{
    void* p0;
    void* p8;
};

struct Metadata_1411C3980
{
    Node_1411C3980* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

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
struct Item_1411C3980;

struct RepeatedPtrFieldBase
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nTotalSize;      // 0x0C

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

unsigned char* sub_00000001411ACBE0(int nField, const Item_1411C3980& tMessage, unsigned char* pTarget);   // 0x00000001411ACBE0

struct Message_1411C3980
{
    void* pVtbl;                                // 0x00
    Metadata_1411C3980 tMetadata;               // 0x08
    unsigned int nHasBits;                      // 0x10
    int nCachedSize;                            // 0x14
    RepeatedPtrField<Item_1411C3980> tFirst;    // 0x18
    char aPad28[8];                             // 0x28
    RepeatedPtrField<Item_1411C3980> tSecond;   // 0x30

    int first_size() const
    {
        return tFirst.size();
    }

    const Item_1411C3980& first(int nIndex) const
    {
        return tFirst.Get(nIndex);
    }

    int second_size() const
    {
        return tSecond.size();
    }

    const Item_1411C3980& second(int nIndex) const
    {
        return tSecond.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411C3980
unsigned char* Message_1411C3980::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < first_size(); i++)
        pTarget = sub_00000001411ACBE0(1, first(i), pTarget);
    for (int i = 0; i < second_size(); i++)
        pTarget = sub_00000001411ACBE0(2, second(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
