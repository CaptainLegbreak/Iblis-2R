// Ported by tools/clone_port.py from the verified 0x0000000141201440 (Message_1412217A0::Serialize): the same code once relocations are masked.
// Writes the message's two optional sub-message fields and its optional field 3, then any unknown fields it carries.
struct Node_141201440
{
    void* p0;
    void* p8;
};

struct Metadata_141201440
{
    Node_141201440* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
unsigned char* sub_0000000140711FE0(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140711FE0
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_1412217A0;
extern Message_1412217A0* g_0000000141E0FF48;   // 0x0000000141E0FF48
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1412217A0
{
    void* pVtbl;                // 0x00
    Metadata_141201440 tMetadata;   // 0x08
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
        return pFirst ? *pFirst : *g_0000000141E0FF48->pFirst;
    }

    const IMessage& second() const
    {
        return pSecond ? *pSecond : *g_0000000141E0FF48->pSecond;
    }

    unsigned char* sub_000000014121EA40(unsigned char* pTarget);
};

// 0x000000014121EA40
unsigned char* Message_1412217A0::sub_000000014121EA40(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118EFD0(1, const_cast<IMessage*>(&first()), pTarget);
    if (HasBit(1))
        pTarget = sub_000000014118EFD0(2, const_cast<IMessage*>(&second()), pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140711FE0(3, pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
