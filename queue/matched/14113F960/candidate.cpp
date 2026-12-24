struct Node_14113F960
{
    void* p0;
    void* p8;
};

struct Metadata_14113F960
{
    Node_14113F960* pNode;
    int Size();   // 0x00000001409F32A0
};

struct Element_14113F960;

int MessageSize_141128600(Element_14113F960* pElement);   // 0x0000000141128600

struct Repeated_14113F960
{
    Element_14113F960** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_14113F960* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_14113F960
{
    void* pVtbl;
    Metadata_14113F960 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_14113F960 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x000000014113F960
int Message_14113F960::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += MessageSize_141128600(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.Size();
    nCachedSize = nTotal;
    return nTotal;
}
