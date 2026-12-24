// Ported by tools/clone_port.py from the verified 0x000000014113F960 (Message_14113F960::ByteSize): the same code once relocations are masked.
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

int sub_000000014113E1D0(Element_14113F960* pElement);   // 0x000000014113E1D0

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

    int sub_0000000141137130();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x0000000141137130
int Message_14113F960::sub_0000000141137130()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_000000014113E1D0(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.Size();
    nCachedSize = nTotal;
    return nTotal;
}
