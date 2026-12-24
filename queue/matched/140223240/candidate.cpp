struct Unk140223240Node
{
    void* pFirst;                           // 0x00
};

struct Unk140223240
{
    char unk0x00[0x08];
    Unk140223240Node* pNode;                    // 0x08
};

struct Vector_140221330
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140221330
};

// 0x0000000140223240
void* sub_0000000140223240(Unk140223240* pThis, void** ppKey)
{
    ((Vector_140221330*)(pThis->pNode))->Resize((unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
