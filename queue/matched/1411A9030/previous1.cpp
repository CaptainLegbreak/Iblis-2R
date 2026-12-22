// Writes the message's three optional sub-message fields, then any unknown fields.
struct Node_1411A9030
{
    void* p0;
    void* p8;
};

struct Metadata_1411A9030
{
    Node_1411A9030* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60
unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411AE110(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411AE110

struct Message_1411A9030;
extern Message_1411A9030* g_0000000141E0FA40;   // 0x0000000141E0FA40
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1411A9030
{
    void* pVtbl;                                                  // 0x00
    Metadata_1411A9030 tMetadata;                                 // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    int nCachedSize;                                              // 0x14
    IMessage* pFirst;   // 0x18
    IMessage* pSecond;   // 0x20
    IMessage* pThird;   // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411A9030
unsigned char* Message_1411A9030::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001411ADA60(1, pFirst ? pFirst : g_0000000141E0FA40->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_000000014118E0E0(2, pSecond ? pSecond : g_0000000141E0FA40->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001411AE110(3, pThird ? pThird : g_0000000141E0FA40->pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
