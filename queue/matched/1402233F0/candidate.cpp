struct Unk1402233F0Node
{
    void* pFirst;                           // 0x00
};

struct Unk1402233F0
{
    char unk0x00[0x08];
    Unk1402233F0Node* pNode;                    // 0x08
};

struct Array;
void sub_000000014021F2D0(Array*a,unsigned long long required);   // 0x000000014021F2D0

// 0x00000001402233F0
void* sub_00000001402233F0(Unk1402233F0* pThis, void** ppKey)
{
    sub_000000014021F2D0((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
