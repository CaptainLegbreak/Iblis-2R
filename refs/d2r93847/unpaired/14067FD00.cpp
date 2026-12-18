struct sub_000000014067FD00_Node
{
    char _unk0x00[0x10];
    sub_000000014067FD00_Node* pNext;                   // +0x10
};

// 0x000000014067FD00
bool sub_000000014067FD00(void* pContext, void* pKey, sub_000000014067FD00_Node* pNode)
{
    return pNode && (pNode == (sub_000000014067FD00_Node*)pKey || sub_000000014067FD00(pContext, pKey, pNode->pNext));
}
