// Writes the message's three set fields, then any unknown fields it carries.
struct Node_0000000140714BB0
{
    void* p0;
    void* p8;
};

struct Metadata_0000000140714BB0
{
    Node_0000000140714BB0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140711FE0(int nField, long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain bytes, as the other field writers here do
unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain bytes, as the other field writers here do

struct Message_0000000140714BB0
{
    void* pVtbl;
    Metadata_0000000140714BB0 tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    long long nField1;                     // 0x18
    long long nField2;                     // 0x20
    unsigned long long nField3;            // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000140714BB0
unsigned char* Message_0000000140714BB0::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = sub_0000000140711FE0(1, nField1, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140711FE0(2, nField2, pTarget);
    if (HasBit(2))
        pTarget = sub_0000000140713C40(3, nField3, pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
