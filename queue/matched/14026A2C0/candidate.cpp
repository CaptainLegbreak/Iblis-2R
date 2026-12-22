struct Unk14026A2C0Node
{
    void* pFirst;                           // 0x00
};

struct Unk14026A2C0
{
    char unk0x00[0x08];
    Unk14026A2C0Node* pNode;                    // 0x08
};

struct Array;
void sub_0000000140266360(Array*a,unsigned long long required);   // 0x0000000140266360

// 0x000000014026A2C0
void* sub_000000014026A2C0(Unk14026A2C0* pThis, void** ppKey)
{
    sub_0000000140266360((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
