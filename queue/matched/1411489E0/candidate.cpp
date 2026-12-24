void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20

struct Node_1411489E0
{
    void* p0;
    void* p8;
};

struct Metadata_1411489E0
{
    Node_1411489E0* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

// A message with one 32-bit field.
struct Message_1411489E0
{
    void* pVtbl;
    Metadata_1411489E0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    int n14;
    int nValue;                     // 0x18

    void SerializeWithCachedSizes(void* pOutput);
};

// Writes field 1 (tag 8, then the varint) when set, then any unknown fields.
// 0x00000001411489E0
void Message_1411489E0::SerializeWithCachedSizes(void* pOutput)
{
    if (nHasBits & 1)
    {
        int n = nValue;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1D20(pOutput, n);
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        tMetadata.Forward(pOutput);
}
