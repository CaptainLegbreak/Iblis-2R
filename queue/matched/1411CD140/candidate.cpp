void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30

struct Node_1411CD140
{
    void* p0;
    void* p8;
};

struct Metadata_1411CD140
{
    Node_1411CD140* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

// A message with one 32-bit field.
struct Message_1411CD140
{
    void* pVtbl;
    Metadata_1411CD140 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int n14;
    int nValue;                     // 0x18

    void SerializeWithCachedSizes(void* pOutput);
};

// Writes field 1 (tag 8, then the varint) when set, then any unknown fields.
// 0x00000001411CD140
void Message_1411CD140::SerializeWithCachedSizes(void* pOutput)
{
    if (nHasBits & 1)
    {
        int n = nValue;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, n);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        tMetadata.Forward(pOutput);
}
