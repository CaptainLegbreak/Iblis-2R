struct Node_00000001412B6D80
{
    void* p0;
    void* p8;
};

struct Metadata_00000001412B6D80
{
    Node_00000001412B6D80* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Element_00000001412B6D80;

unsigned char* sub_00000001412B7020(void* pUnused, Element_00000001412B6D80* pElement, unsigned char* pTarget);   // 0x00000001412B7020

struct Message_00000001412B6D80
{
    void* pVtbl;
    Metadata_00000001412B6D80 tMetadata;    // 0x08
    char aUnk10[0x18 - 0x10];
    Element_00000001412B6D80** ppElements;  // 0x18
    int nElements;                          // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// Writes each element of the repeated message field, then any unknown fields.
// 0x00000001412B6D80
unsigned char* Message_00000001412B6D80::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < nElements; ++i)
        pTarget = sub_00000001412B7020(this, ppElements[i], pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        return tMetadata.Get(pTarget);
    return pTarget;
}
