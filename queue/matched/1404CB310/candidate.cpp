int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10

struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};

// Walks the list until a node's key compares equal and returns the link just before it.
// 0x00000001404CB310
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey)
{
    sub_00000001404CB310_Node* pPrev = pHead;
    sub_00000001404CB310_Node* pNode = pHead->pNext;
    if (pNode)
    {
        void* pKey = *ppKey;
        do
        {
            if (!sub_0000000140B4BC10((const char*)pKey, (const char*)pNode->pKey))
                break;
            pPrev = pNode;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return pPrev;
}
