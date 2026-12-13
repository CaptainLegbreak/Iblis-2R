struct Node_1411C4020
{
    void* p0;
    void* p8;
};

struct Metadata_1411C4020
{
    Node_1411C4020* pNode;
    int UnknownFieldsSize();   // 0x0000000140A6CFB0
};

struct Element_1411C4020;

int sub_00000001411ACCC0(Element_1411C4020* pElement);   // 0x00000001411ACCC0

struct Repeated_1411C4020
{
    Element_1411C4020** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_1411C4020* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_1411C4020
{
    void* pVtbl;
    Metadata_1411C4020 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_1411C4020 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x00000001411C4020
int Message_1411C4020::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_00000001411ACCC0(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.UnknownFieldsSize();
    nCachedSize = nTotal;
    return nTotal;
}
