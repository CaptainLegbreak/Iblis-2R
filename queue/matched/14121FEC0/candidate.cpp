// Writes optional sub-message field 1, repeated sub-message field 2 and optional sub-message field 3, then any unknown fields.
struct Node_14121FEC0
{
    void* p0;
    void* p8;
};

struct Metadata_14121FEC0
{
    Node_14121FEC0* pNode;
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

struct RepeatedPtrFieldBase
{
    void** ppElements;
    int nSize;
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

struct Message_14118EFD0;
struct Item_14121FEC0;

struct Message
{
    char aUnknown0[0x18];
    Message_14118EFD0* pField1;
    char aUnknown20[0x18];
    Message_14118EFD0* pField3;
};

extern Message* g_0000000141E0FF60;   // 0x0000000141E0FF60

unsigned char* sub_000000014118EFD0(int nField, const Message_14118EFD0& tMessage, unsigned char* pTarget);   // 0x000000014118EFD0
unsigned char* sub_0000000141196360(int nField, const Item_14121FEC0& tMessage, unsigned char* pTarget);   // 0x0000000141196360
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_14121FEC0
{
    void* pVtbl;
    Metadata_14121FEC0 tMetadata;
    union { unsigned char nFirstByte; unsigned int nHasBits; };
    int nCachedSize;
    Message_14118EFD0* pField1;
    RepeatedPtrField<Item_14121FEC0> tItems;
    void* pUnknown30;
    Message_14118EFD0* pField3;

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014121FEC0
unsigned char* Message_14121FEC0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118EFD0(1, pField1 ? *pField1 : *g_0000000141E0FF60->pField1, pTarget);
    for (int i = 0; i < tItems.size(); i++)
        pTarget = sub_0000000141196360(2, tItems.Get(i), pTarget);
    if (HasBit(2))
        pTarget = sub_000000014118EFD0(3, pField3 ? *pField3 : *g_0000000141E0FF60->pField3, pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
