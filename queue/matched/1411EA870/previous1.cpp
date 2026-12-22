// Writes the message's three sub-message fields when they are set, then any unknown fields it carries.
struct IMessage;

struct Node_1411EA870
{
    void* p0;
    void* p8;
};

struct Metadata_1411EA870
{
    Node_1411EA870* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct Message_1411EA870
{
    void* pVtbl;                            // 0x00
    Metadata_1411EA870 tMetadata;           // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                        // 0x14
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
    IMessage* pThird;                       // 0x28

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_1411EA870* g_0000000141E0FD40;   // 0x0000000141E0FD40
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60
unsigned char* sub_00000001411F7C80(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411F7C80

// 0x00000001411EA870
unsigned char* Message_1411EA870::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_000000014118E0E0(1, pFirst ? pFirst : g_0000000141E0FD40->pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_00000001411ADA60(2, pSecond ? pSecond : g_0000000141E0FD40->pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001411F7C80(3, pThird ? pThird : g_0000000141E0FD40->pThird, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
