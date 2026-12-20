struct Node_1411C47F0
{
    void* p0;
    void* p8;
};

struct Unknown_14074CA20;
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Metadata_1411C47F0
{
    Node_1411C47F0* pNode;
};

struct Element_1411C47F0;

int sub_00000001411C4C20(Element_1411C47F0* pElement);   // 0x00000001411C4C20

struct Repeated_1411C47F0
{
    Element_1411C47F0** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_1411C47F0* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_1411C47F0
{
    void* pVtbl;
    Metadata_1411C47F0 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_1411C47F0 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x00000001411C47F0
int Message_1411C47F0::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_00000001411C4C20(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_14074CA20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
