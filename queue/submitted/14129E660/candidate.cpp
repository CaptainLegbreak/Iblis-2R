// Writes the message's three optional sub-message fields, then any unknown fields.
struct Node_14129E660
{
    void* p0;
    void* p8;
};

struct Metadata_14129E660
{
    Node_14129E660* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct IMessage;
struct Message_1411AC7D0;

unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E480
unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411AC7D0(int nField, const Message_1411AC7D0& tMessage, unsigned char* pTarget);   // 0x00000001411AC7D0

struct Message_14129E660;
extern Message_14129E660* g_0000000141E10448;   // 0x0000000141E10448
// iblis: differs this is the message's default instance; the field reads need its type

struct Message_14129E660
{
    void* pVtbl;                                                  // 0x00
    Metadata_14129E660 tMetadata;                                 // 0x08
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

// 0x000000014129E660
unsigned char* Message_14129E660::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E480(1, pFirst ? pFirst : g_0000000141E10448->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_000000014118E0E0(2, pSecond ? pSecond : g_0000000141E10448->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001411AC7D0(3, *(const Message_1411AC7D0*)(pThird ? pThird : g_0000000141E10448->pThird), pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
