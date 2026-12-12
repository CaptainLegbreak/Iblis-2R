struct Unk1402691F0Node
{
    void* pFirst;                           // 0x00
};

struct Unk1402691F0
{
    char unk0x00[0x08];
    Unk1402691F0Node* pNode;                    // 0x08
};

void sub_00000001402660B0(Unk1402691F0Node* pNode, void* pKey);   // 0x00000001402660B0

// 0x00000001402691F0
void* sub_00000001402691F0(Unk1402691F0* pThis, void** ppKey)
{
    sub_00000001402660B0(pThis->pNode, *ppKey);
    return pThis->pNode->pFirst;
}
