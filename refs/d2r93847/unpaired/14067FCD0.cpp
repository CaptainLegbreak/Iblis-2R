struct sub_000000014067FCD0_Node
{
    int nKey;                                        // +0x00
    char _unk0x04[0xC];
    sub_000000014067FCD0_Node* pNext;                   // +0x10
};

// 0x000000014067FCD0
bool sub_000000014067FCD0(void* pContext, int nKey, sub_000000014067FCD0_Node* pNode)
{
    return pNode && (pNode->nKey == nKey || sub_000000014067FCD0(pContext, nKey, pNode->pNext));
}
