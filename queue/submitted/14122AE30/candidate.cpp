// Ported by tools/clone_port.py from the verified 0x00000001411C4020 (Message_1411C4020::ByteSize): the same code once relocations are masked.
struct Node_1411C4020
{
    void* p0;
    void* p8;
};

struct Metadata_1411C4020
{
    Node_1411C4020* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Element_1411C4020;

int sub_000000014122B250(Element_1411C4020* pElement);   // 0x000000014122B250
// iblis: differs same helper call with opaque element view; the verified prototype names the item type.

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

    int sub_000000014122AE30();
};

// Lite message size: one tag byte per element of the repeated message field plus each element's framed size, then
// any unknown fields; caches the total.
// 0x000000014122AE30
int Message_1411C4020::sub_000000014122AE30()
{
    int nTotal = tElements.size();
    for (int i = 0; i < tElements.size(); ++i)
        nTotal += sub_000000014122B250(tElements.Get(i));
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += tMetadata.Size();
    nCachedSize = nTotal;
    return nTotal;
}
