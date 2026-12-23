// Writes the message's two optional sub-message fields and its optional field 3, then any unknown fields it carries.
struct Node_1411ED490
{
    void* p0;
    void* p8;
};

struct Metadata_1411ED490
{
    Node_1411ED490* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60
unsigned char* sub_0000000140A6C790(int nField, unsigned long long pValue, unsigned char* pTarget);   // 0x0000000140A6C790
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_1411ED490;
struct Message_1411ED240;
extern Message_1411ED240* const DeclineInvitationRequest_default_instance_;   // 0x0000000141E0FDA8
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411ED490
{
    void* pVtbl;                // 0x00
    Metadata_1411ED490 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;            // 0x14
    IMessage* pFirst;           // 0x18
    IMessage* pSecond;          // 0x20
    unsigned long long pThird;               // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const IMessage& first() const
    {
        return pFirst ? *pFirst : *(*(Message_1411ED490**)&DeclineInvitationRequest_default_instance_)->pFirst;
    }

    const IMessage& second() const
    {
        return pSecond ? *pSecond : *(*(Message_1411ED490**)&DeclineInvitationRequest_default_instance_)->pSecond;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411ED490
unsigned char* Message_1411ED490::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E0E0(1, const_cast<IMessage*>(&first()), pTarget);
    if (HasBit(1))
        pTarget = sub_00000001411ADA60(2, const_cast<IMessage*>(&second()), pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140A6C790(3, pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
