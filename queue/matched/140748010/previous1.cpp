// Writes two string fields and two optional sub-message fields, then unknown fields.
struct IMessage;

struct Node_140748010
{
    void* p0;
    void* p8;
};

struct Metadata_140748010
{
    Node_140748010* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

struct String_140713C40
{
    const char* pData;
    int nSize;
};

struct Message_140748010
{
    void* pVtbl;                                                // 0x00
    Metadata_140748010 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    String_140713C40* pFirst;                                   // 0x18
    String_140713C40* pSecond;                                  // 0x20
    IMessage* pThird;                                           // 0x28
    IMessage* pFourth;                                          // 0x30

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Message_140748010* g_0000000141DDCE48;   // 0x0000000141DDCE48
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_0000000140713C40(int nField, const String_140713C40* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs returns unsigned char* target pointer in protobuf serializer
unsigned char* sub_00000001407131E0(int nField, IMessage* pMessage, unsigned char* pTarget);               // 0x00000001407131E0
unsigned char* sub_00000001407251B0(int nField, IMessage* pMessage, unsigned char* pTarget);               // 0x00000001407251B0

// 0x0000000140748010
unsigned char* Message_140748010::Serialize(unsigned char* pTarget)
{
    if (nFirstByte & 1)
        pTarget = sub_0000000140713C40(1, pFirst, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140713C40(2, pSecond, pTarget);
    if (HasBit(2))
        pTarget = sub_00000001407131E0(3, pThird ? pThird : g_0000000141DDCE48->pThird, pTarget);
    if (HasBit(3))
        pTarget = sub_00000001407251B0(4, pFourth ? pFourth : g_0000000141DDCE48->pFourth, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
