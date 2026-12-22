struct Node_1411DBE00
{
    void* p0;
    void* p8;
};

struct Metadata_1411DBE00
{
    Node_1411DBE00* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Element_1411DBE00;

struct Item_1412B8610;
int sub_00000001411DC280(Item_1412B8610* pElement);   // 0x00000001411DC280

struct Repeated_1411DBE00
{
    Element_1411DBE00** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_1411DBE00* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_1411DBE00
{
    void* pVtbl;
    Metadata_1411DBE00 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_1411DBE00 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x00000001411DBE00
int Message_1411DBE00::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_00000001411DC280(reinterpret_cast<Item_1412B8610*>(tElements.Get(i)));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.Size();
    nCachedSize = nTotal;
    return nTotal;
}
