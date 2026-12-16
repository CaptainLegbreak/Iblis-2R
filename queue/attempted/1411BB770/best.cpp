// Writes every element of the message's repeated sub-message field, then any unknown fields it carries.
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

struct Sub_1411BB770;

struct Node_1411BB770
{
    void* p0;
    void* p8;
};

struct Metadata_1411BB770
{
    Node_1411BB770* pNode;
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

unsigned char* sub_00000001411C27D0(int nField, const Sub_1411BB770& tMessage, unsigned char* pTarget);   // 0x00000001411C27D0

// protobuf's WireFormatLite::WriteMessageNoVirtualToArray, out of line at 0x1411C27D0 behind this inline forwarder.
template <typename T>
inline unsigned char* WriteMessageNoVirtualToArray(int nField, const T& tValue, unsigned char* pTarget)
{
    return sub_00000001411C27D0(nField, tValue, pTarget);
}

struct Message_1411BB770
{
    void* pVtbl;
    Metadata_1411BB770 tMetadata;       // 0x08
    RepeatedPtrField<Sub_1411BB770> tItems;  // 0x10

    const Metadata_1411BB770& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1411BB770& items(int nIndex) const
    {
        return this->tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411BB770
unsigned char* Message_1411BB770::Serialize(unsigned char* pTarget)
{
    for (unsigned int i = 0; i < (unsigned int)items_size(); i++)
        pTarget = sub_00000001411C27D0(1, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
