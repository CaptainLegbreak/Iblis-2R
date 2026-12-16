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

struct Node_1411B3860
{
    void* p0;
    void* p8;
};

struct Metadata_1411B3860
{
    Node_1411B3860* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct RepeatedField
{
    unsigned long long* pElements;
    int nSize;
    int nTotal;

    int size() const
    {
        return nSize;
    }

    const unsigned long long& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return pElements[nIndex];
    }
};

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain values

struct Message_1411B3860
{
    void* pVtbl;
    Metadata_1411B3860 tMetadata;   // 0x08
    unsigned int nHasBits;   // 0x10
    unsigned long long nValue;   // 0x18
    RepeatedField tItems;   // 0x20

    bool has_value() const
    {
        return (nHasBits & 1) != 0;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411B3860
unsigned char* Message_1411B3860::Serialize(unsigned char* pTarget)
{
    if (has_value())
        pTarget = sub_0000000140713C40(1, nValue, pTarget);
    for (int i = 0; i < tItems.size(); i++)
        pTarget = sub_0000000140713C40(2, tItems.Get(i), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
