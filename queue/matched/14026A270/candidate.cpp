struct Unk14026A270Node
{
    void* pFirst;                           // 0x00
};

struct Unk14026A270
{
    char unk0x00[0x08];
    Unk14026A270Node* pNode;                    // 0x08
};

void sub_00000001402661B0(Unk14026A270Node* pNode, void* pKey);   // 0x00000001402661B0

// 0x000000014026A270
void* sub_000000014026A270(Unk14026A270* pThis, void** ppKey)
{
    sub_00000001402661B0(pThis->pNode, *ppKey);
    return pThis->pNode->pFirst;
}
