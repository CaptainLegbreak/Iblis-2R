struct Unk140250970Node
{
    void* pFirst;                           // 0x00
};

struct Unk140250970
{
    char unk0x00[0x08];
    Unk140250970Node* pNode;                    // 0x08
};

void sub_000000014024BEB0(Unk140250970Node* pNode, void* pKey);   // 0x000000014024BEB0

// 0x0000000140250970
void* sub_0000000140250970(Unk140250970* pThis, void** ppKey)
{
    sub_000000014024BEB0(pThis->pNode, *ppKey);
    return pThis->pNode->pFirst;
}
