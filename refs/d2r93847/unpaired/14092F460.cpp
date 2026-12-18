struct sub_000000014092F460_Node
{
    char _unk0x00[0x8];
    sub_000000014092F460_Node* pNext;                   // +0x8
};

// 0x000000014092F460
bool sub_000000014092F460(void* pContext, void* pKey, sub_000000014092F460_Node* pNode)
{
    return pNode && (pNode == (sub_000000014092F460_Node*)pKey || sub_000000014092F460(pContext, pKey, pNode->pNext));
}
