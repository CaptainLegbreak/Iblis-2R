// D2R-only: finds the node for a key and returns its value at +0x48, or null. Written from the disassembly.

struct Unk_1417D25D0_Node
{
    char _unk0x00[0x48];
    void* pValue;   // +0x48
};

struct Unk_1417D25D0_Iterator
{
    Unk_1417D25D0_Node* pNode;
    void* pOwner;
    void* pBucket;
    unsigned long long nHash;
};

struct Unk_1417D25D0
{
    Unk_1417D25D0_Iterator sub_00000001417D2810(void* pKey);   // 0x00000001417D2810
};

// 0x00000001417D25D0
void* sub_00000001417D25D0(Unk_1417D25D0* pThis, void* pKey)
{
    const Unk_1417D25D0_Iterator it = pThis->sub_00000001417D2810(pKey);
    return it.pNode ? it.pNode->pValue : nullptr;
}
