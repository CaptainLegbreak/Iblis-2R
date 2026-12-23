// Writes the message's optional field 1 and its oneof field (10 to 13), then any unknown fields it carries.
struct Node_1411D1C90
{
    void* p0;
    void* p8;
};

struct Metadata_1411D1C90
{
    Node_1411D1C90* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140711FE0(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140711FE0
// iblis: differs protobuf field writer: the target is the output byte pointer
unsigned char* sub_0000000140713C40(int nField, void* pValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs protobuf field writer: the target is the output byte pointer

struct Message_1411D1C90
{
    void* pVtbl;                    // 0x00
    Metadata_1411D1C90 tMetadata;   // 0x08
    unsigned char nHasBits;         // 0x10
    int nCachedSize;                // 0x14
    void* pFirst;                   // 0x18
    void* pValue;                   // 0x20
    int nValueCase;                 // 0x28

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x00000001411D1C90
unsigned char* Message_1411D1C90::Serialize(unsigned char* pTarget)
{
    if (nHasBits & 1)
        pTarget = sub_0000000140713C40(1, pFirst, pTarget);
    if (nValueCase == 10)
        pTarget = sub_0000000140711FE0(10, pValue, pTarget);
    if (nValueCase == 11)
        pTarget = sub_0000000140713C40(11, pValue, pTarget);
    if (nValueCase == 12)
        pTarget = sub_0000000140713C40(12, pValue, pTarget);
    if (nValueCase == 13)
        pTarget = sub_0000000140713C40(13, pValue, pTarget);
    if (tMetadata.HasFields())
        return tMetadata.Get(pTarget);
    return pTarget;
}
