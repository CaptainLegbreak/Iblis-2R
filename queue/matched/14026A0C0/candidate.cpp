struct Unk14026A0C0Node
{
    void* pFirst;                           // 0x00
};

struct Unk14026A0C0
{
    char unk0x00[0x08];
    Unk14026A0C0Node* pNode;                    // 0x08
};

struct Vector_140268210
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140268210
};

// 0x000000014026A0C0
void* sub_000000014026A0C0(Unk14026A0C0* pThis, void** ppKey)
{
    ((Vector_140268210*)(pThis->pNode))->Resize((unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
