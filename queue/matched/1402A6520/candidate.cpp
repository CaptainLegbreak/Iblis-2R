struct Unk1402A6520Node
{
    void* pFirst;                           // 0x00
};

struct Unk1402A6520
{
    char unk0x00[0x08];
    Unk1402A6520Node* pNode;                    // 0x08
};

struct Vector_1402A51E0
{
    void Resize(unsigned long long nNewSize);   // 0x00000001402A51E0
};

// 0x00000001402A6520
void* sub_00000001402A6520(Unk1402A6520* pThis, void** ppKey)
{
    ((Vector_1402A51E0*)(pThis->pNode))->Resize((unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
