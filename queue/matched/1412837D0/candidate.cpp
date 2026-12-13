// Writes the message's two set fields, then any unknown fields it carries.
struct Node_00000001412837D0
{
    void* p0;
    void* p8;
};

struct Metadata_00000001412837D0
{
    Node_00000001412837D0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain bytes, as the other field writers here do

struct Message_00000001412837D0
{
    void* pVtbl;
    Metadata_00000001412837D0 tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    unsigned long long nField1;            // 0x18
    unsigned long long nField2;            // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001412837D0
unsigned char* Message_00000001412837D0::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = sub_0000000140713C40(1, nField1, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140713C40(2, nField2, pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
