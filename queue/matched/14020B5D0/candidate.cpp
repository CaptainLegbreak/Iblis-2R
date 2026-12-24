struct Unk14020B5D0Node
{
    void* pFirst;                           // 0x00
};

struct Unk14020B5D0
{
    char unk0x00[0x08];
    Unk14020B5D0Node* pNode;                    // 0x08
};

struct Array;
void sub_0000000140206B60(Array*a,unsigned long long required);   // 0x0000000140206B60

// 0x000000014020B5D0
void* sub_000000014020B5D0(Unk14020B5D0* pThis, void** ppKey)
{
    sub_0000000140206B60((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
