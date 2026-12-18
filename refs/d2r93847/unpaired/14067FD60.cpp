struct sub_000000014067FD60_Node
{
    char _unk0x00[0x20];
    sub_000000014067FD60_Node* pNext;                   // +0x20
};

// 0x000000014067FD60
bool sub_000000014067FD60(void* pContext, void* pKey, sub_000000014067FD60_Node* pNode)
{
    return pNode && (pNode == (sub_000000014067FD60_Node*)pKey || sub_000000014067FD60(pContext, pKey, pNode->pNext));
}
