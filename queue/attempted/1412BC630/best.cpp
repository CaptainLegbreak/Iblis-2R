// Writes the message's optional sub-message field 1 and repeated sub-message field 2, then any unknown fields it carries.
struct Node_1412BC630
{
    void* p0;
    void* p8;
};

struct Metadata_1412BC630
{
    Node_1412BC630* pNode;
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
struct Item_1412BC630;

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

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411ACBE0(int nField, const Item_1412BC630& tMessage, unsigned char* pTarget);   // 0x00000001411ACBE0

struct Message_1412BC630;
extern Message_1412BC630* g_0000000141E10538;   // 0x0000000141E10538
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1412BC630
{
    void* pVtbl;                                // 0x00
    Metadata_1412BC630 tMetadata;                  // 0x08
    unsigned char nHasBits;                     // 0x10
    int nCachedSize;                            // 0x14
    IMessage* pSub;                             // 0x18
    RepeatedPtrField<Item_1412BC630> tItems;       // 0x20

    const IMessage& sub() const
    {
        return pSub ? *pSub : *g_0000000141E10538->pSub;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Item_1412BC630& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412BC630
unsigned char* Message_1412BC630::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_000000014118E0E0(1, const_cast<IMessage*>(&sub()), pTarget);
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_00000001411ACBE0(2, items(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
