// Writes the message's two optional sub-message fields and its optional field 3, then any unknown fields it carries.
struct Node_1411B9720
{
    void* p0;
    void* p8;
};

struct Metadata_1411B9720
{
    Node_1411B9720* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_00000001411C24E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411C24E0
struct Message_1411AE110;
unsigned char* sub_00000001411AE110(int nField, const Message_1411AE110& tMessage, unsigned char* pTarget);   // 0x00000001411AE110
unsigned char* sub_0000000140713C40(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_1411B9720;
extern Message_1411B9720* g_0000000141E0FAB8;   // 0x0000000141E0FAB8
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411B9720
{
    void* pVtbl;                // 0x00
    Metadata_1411B9720 tMetadata;   // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;            // 0x14
    IMessage* pFirst;           // 0x18
    IMessage* pSecond;          // 0x20
    void* pThird;               // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    const IMessage& first() const
    {
        return pFirst ? *pFirst : *g_0000000141E0FAB8->pFirst;
    }

    const IMessage& second() const
    {
        return pSecond ? *pSecond : *g_0000000141E0FAB8->pSecond;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411B9720
unsigned char* Message_1411B9720::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001411C24E0(1, const_cast<IMessage*>(&first()), pTarget);
    if (HasBit(1))
        pTarget = sub_00000001411AE110(2, *(const Message_1411AE110*)(const_cast<IMessage*>(&second())), pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140713C40(3, pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
