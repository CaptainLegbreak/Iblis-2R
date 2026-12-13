// Writes the message's two set fields, then any unknown fields it carries.
struct Node_0000000141175C40
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141175C40
{
    Node_0000000141175C40* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70
unsigned char* sub_0000000140711FE0(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0

struct Message_0000000141175C40
{
    void* pVtbl;
    Metadata_0000000141175C40 tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    unsigned long long nField2;            // 0x18
    int nField1;                           // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141175C40
unsigned char* Message_0000000141175C40::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (nHasBits & 1)
        pOut = sub_0000000140719C70(1, nField1, pOut);
    if (nHasBits & 2)
        pOut = sub_0000000140711FE0(2, nField2, pOut);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        pOut = tMetadata.Get(pOut);
    return pOut;
}
