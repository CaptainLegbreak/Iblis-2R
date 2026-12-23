// Writes the message's optional field 1 and two optional sub-message fields, then any unknown fields it carries.
struct Node_141273CB0
{
    void* p0;
    void* p8;
};

struct Metadata_141273CB0
{
    Node_141273CB0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_00000001412796D0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001412796D0
unsigned char* sub_0000000140713C40(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_141273CB0;
extern void* ClientSdkVersionInfo_default_instance_;   // 0x0000000141E102B8
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_141273CB0
{
    void* pVtbl;                // 0x00
    Metadata_141273CB0 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;            // 0x14
    void* pFirst;               // 0x18
    IMessage* pSecond;          // 0x20
    IMessage* pThird;           // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const IMessage& second() const
    {
        return pSecond ? *pSecond : *((Message_141273CB0*)ClientSdkVersionInfo_default_instance_)->pSecond;
    }

    const IMessage& third() const
    {
        return pThird ? *pThird : *((Message_141273CB0*)ClientSdkVersionInfo_default_instance_)->pThird;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141273CB0
unsigned char* Message_141273CB0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000140713C40(1, pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_00000001412796D0(2, const_cast<IMessage*>(&second()), pTarget);
    if (HasBit(2))
        pTarget = sub_00000001412796D0(3, const_cast<IMessage*>(&third()), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
