// Writes the message's uint32 field 1 and field 2 (through 0x140719C70) (field 1 at 0x18, field 2 at 0x1C) when each is set, then any unknown fields
// it carries.
struct Node_0000000141276820
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141276820
{
    Node_0000000141276820* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_0000000141276820
{
    void* pVtbl;
    Metadata_0000000141276820 tMetadata;    // 0x08
    unsigned int bHasFirst : 1;             // 0x10
    unsigned int bHasSecond : 1;
    unsigned int nUnknown14;
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
};

unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6C720
unsigned char* sub_0000000140719C70(int nField, unsigned int nValue, unsigned char* pTarget);   // 0x0000000140719C70

// 0x0000000141276820
unsigned char* sub_0000000141276820(Message_0000000141276820* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->bHasFirst)
        pOut = sub_0000000140A6C720(1, pThis->nFirst, pOut);
    if (pThis->bHasSecond)
        pOut = sub_0000000140719C70(2, pThis->nSecond, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
