struct Unk140223440Node
{
    void* pFirst;                           // 0x00
};

struct Unk140223440
{
    char unk0x00[0x08];
    Unk140223440Node* pNode;                    // 0x08
};

struct Array;
void sub_000000014021F480(Array*a,unsigned long long required);   // 0x000000014021F480

// 0x0000000140223440
void* sub_0000000140223440(Unk140223440* pThis, void** ppKey)
{
    sub_000000014021F480((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
