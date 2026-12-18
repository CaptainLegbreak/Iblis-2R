// D2R-only: finds the node for a key and returns its value at +0x50, or null. Written from the disassembly.

struct Unk_1417D2600_Node
{
    char _unk0x00[0x50];
    void* pValue;   // +0x50
};

struct Unk_1417D2600_Iterator
{
    Unk_1417D2600_Node* pNode;
    void* pOwner;
    void* pBucket;
    unsigned long long nHash;
};

struct Unk_1417D2600
{
    Unk_1417D2600_Iterator sub_00000001417D2940(void* pKey);   // 0x00000001417D2940
};

// 0x00000001417D2600
void* sub_00000001417D2600(Unk_1417D2600* pThis, void* pKey)
{
    const Unk_1417D2600_Iterator it = pThis->sub_00000001417D2940(pKey);
    return it.pNode ? it.pNode->pValue : nullptr;
}
