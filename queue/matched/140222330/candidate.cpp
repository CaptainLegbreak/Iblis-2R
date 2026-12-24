struct Unk140222330Node
{
    void* pFirst;                           // 0x00
};

struct Unk140222330
{
    char unk0x00[0x08];
    Unk140222330Node* pNode;                    // 0x08
};

struct Array;
void sub_000000014021F1D0(Array*a,unsigned long long required);   // 0x000000014021F1D0

// 0x0000000140222330
void* sub_0000000140222330(Unk140222330* pThis, void** ppKey)
{
    sub_000000014021F1D0((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
