struct Node_141213D70
{
    void* p0;
    void* p8;
};

struct Metadata_141213D70
{
    Node_141213D70* pNode;
    int UnknownFieldsSize();   // 0x0000000140A6CFB0
};

struct Element_141213D70;

int sub_000000014118FC60(Element_141213D70* pElement);   // 0x000000014118FC60

struct Repeated_141213D70
{
    Element_141213D70** ppElements;         // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    Element_141213D70* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_141213D70
{
    void* pVtbl;
    Metadata_141213D70 tMetadata;           // 0x08
    char aUnk10[0x14 - 0x10];
    int nCachedSize;                        // 0x14
    Repeated_141213D70 tElements;           // 0x18

    int ByteSize();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x0000000141213D70
int Message_141213D70::ByteSize()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_000000014118FC60(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.UnknownFieldsSize();
    nCachedSize = nTotal;
    return nTotal;
}
