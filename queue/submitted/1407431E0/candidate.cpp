// Writes the message's three optional sub-message fields, then any unknown fields.
struct Node_1407431E0
{
    void* p0;
    void* p8;
};

struct Metadata_1407431E0
{
    Node_1407431E0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;

unsigned char* sub_00000001407131E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407131E0
unsigned char* sub_00000001407251B0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407251B0
unsigned char* sub_00000001407252D0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001407252D0

struct Message_1407431E0;
extern Message_1407431E0* g_0000000141DDCE28;   // 0x0000000141DDCE28
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_1407431E0
{
    void* pVtbl;                                                  // 0x00
    Metadata_1407431E0 tMetadata;                                 // 0x08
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

// 0x00000001407431E0
unsigned char* Message_1407431E0::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_00000001407131E0(1, pFirst ? pFirst : g_0000000141DDCE28->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_00000001407251B0(2, pSecond ? pSecond : g_0000000141DDCE28->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001407252D0(3, pThird ? pThird : g_0000000141DDCE28->pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
