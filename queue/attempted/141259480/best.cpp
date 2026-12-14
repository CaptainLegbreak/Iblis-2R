struct Node_0000000141259480
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141259480
{
    Node_0000000141259480* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Element_0000000141259480;

unsigned char* sub_000000014125CFE0(void* pUnused, Element_0000000141259480* pElement, unsigned char* pTarget);   // 0x000000014125CFE0

struct Message_0000000141259480
{
    void* pVtbl;
    Metadata_0000000141259480 tMetadata;    // 0x08
    char aUnk10[0x18 - 0x10];
    Element_0000000141259480** ppElements;  // 0x18
    int nElements;                          // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

// Writes each element of the repeated message field, then any unknown fields.
// 0x0000000141259480
unsigned char* Message_0000000141259480::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < nElements; ++i)
        pTarget = sub_000000014125CFE0(this, ppElements[i], pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        return tMetadata.Get(pTarget);
    return pTarget;
}
