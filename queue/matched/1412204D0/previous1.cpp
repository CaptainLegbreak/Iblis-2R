struct Node_1412204D0
{
    void* p0;
    void* p8;
};

struct Unknown_14074CA20;
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Metadata_1412204D0
{
    Node_1412204D0* pNode;
};

struct Element_1412204D0;

int sub_00000001411968F0(Element_1412204D0* pElement);   // 0x00000001411968F0

struct Repeated_1412204D0
{
    Element_1412204D0** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_1412204D0* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_1412204D0
{
    void* pVtbl;
    Metadata_1412204D0 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_1412204D0 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x00000001412204D0
int Message_1412204D0::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_00000001411968F0(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_14074CA20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
