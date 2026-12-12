struct Node_140405D00 { int nType; int unk0x04; void* unk0x08; short* pData; };
void sub_0000000140402A40(void* pOwner, Node_140405D00* pNode, int nValue, Node_140405D00* pNode2, void* pExtra);   // 0x0000000140402A40
struct Context_140405D00 { void* pVtbl; void* pOwner; };
// 0x0000000140405D00
void sub_0000000140405D00(Context_140405D00* pContext, Node_140405D00** ppNode)
{
    Node_140405D00* pNode = *ppNode;
    int nValue = (pNode && pNode->nType == 3 && pNode->pData) ? pNode->pData[3] : 0;
    sub_0000000140402A40(pContext->pOwner, pNode, nValue, pNode, nullptr);
}
