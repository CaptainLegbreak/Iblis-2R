// Writes the message's two set fields, then any unknown fields it carries.
struct Node_000000014119D8F0
{
    void* p0;
    void* p8;
};

struct Metadata_000000014119D8F0
{
    Node_000000014119D8F0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140A6C720(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140A6C720
unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40

struct Message_000000014119D8F0
{
    void* pVtbl;
    Metadata_000000014119D8F0 tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    unsigned long long nField3;            // 0x18
    int nField2;                           // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x000000014119D8F0
unsigned char* Message_000000014119D8F0::Serialize(unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (HasBit(0))
        pOut = sub_0000000140A6C720(2, nField2, pOut);
    if (HasBit(1))
        pOut = sub_0000000140713C40(3, nField3, pOut);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        pOut = tMetadata.Get(pOut);
    return pOut;
}
