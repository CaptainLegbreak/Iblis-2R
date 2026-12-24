struct Unk14025E7B0Node
{
    void* pFirst;                           // 0x00
};

struct Unk14025E7B0
{
    char unk0x00[0x08];
    Unk14025E7B0Node* pNode;                    // 0x08
};

struct Vector_14025D490
{
    void Resize(unsigned long long nNewSize);   // 0x000000014025D490
};

// 0x000000014025E7B0
void* sub_000000014025E7B0(Unk14025E7B0* pThis, void** ppKey)
{
    ((Vector_14025D490*)(pThis->pNode))->Resize((unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
