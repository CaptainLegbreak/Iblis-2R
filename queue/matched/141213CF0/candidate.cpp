// Ported by tools/clone_port.py from the verified 0x00000001411C3FA0 (Message_1411C3FA0::Serialize): the same code once relocations are masked.
// 0x00000001411C3FA0  Writes every element of the message's repeated sub-message field 1, then any unknown fields it carries.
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

struct Sub_1411C3FA0;

struct Node_1411C3FA0
{
    void* p0;
    void* p8;
};

struct Metadata_1411C3FA0
{
    Node_1411C3FA0* pNode;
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

unsigned char* sub_000000014118FB90(int nField, const Sub_1411C3FA0& tMessage, unsigned char* pTarget);   // 0x000000014118FB90
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_1411C3FA0
{
    void* pVtbl;
    Metadata_1411C3FA0 tMetadata;       // 0x08
    RepeatedPtrField<Sub_1411C3FA0> tItems;  // 0x10

    const Metadata_1411C3FA0& unknown_fields() const
    {
        return tMetadata;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1411C3FA0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* sub_0000000141213CF0(unsigned char* pTarget);
};

// 0x0000000141213CF0
unsigned char* Message_1411C3FA0::sub_0000000141213CF0(unsigned char* pTarget)
{
    for (int i = 0; i < items_size(); i++)
        pTarget = sub_000000014118FB90(1, items(i), pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
