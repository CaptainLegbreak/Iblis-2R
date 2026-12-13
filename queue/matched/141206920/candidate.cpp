// 0x0000000141206920  lane 2r-djd1
// Writes the message's set fields (a 64-bit field 1 and a double field 2), then any unknown fields it carries.
struct Node_0000000141206920
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141206920
{
    Node_0000000141206920* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs this serializer passes the 64-bit field value and the output cursor as plain bytes, as the other field writers here do
unsigned char* sub_0000000140A93C50(int nField, double fValue, unsigned char* pTarget);   // 0x0000000140A93C50

struct Message_0000000141206920
{
    void* pVtbl;
    Metadata_0000000141206920 tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    unsigned long long nField1;            // 0x18
    double fField2;                        // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141206920
unsigned char* Message_0000000141206920::Serialize(unsigned char* pTarget)
{
    if (HasBit(0))
        pTarget = sub_0000000140713C40(1, nField1, pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140A93C50(2, fField2, pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}
