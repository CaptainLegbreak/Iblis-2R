struct Unk140250970Node
{
    void* pFirst;                           // 0x00
};

struct Unk140250970
{
    char unk0x00[0x08];
    Unk140250970Node* pNode;                    // 0x08
};

struct Array;
void sub_000000014024BEB0(Array*a,unsigned long long required);   // 0x000000014024BEB0

// 0x0000000140250970
void* sub_0000000140250970(Unk140250970* pThis, void** ppKey)
{
    sub_000000014024BEB0((Array*)pThis->pNode, (unsigned long long)(*ppKey));
    return pThis->pNode->pFirst;
}
