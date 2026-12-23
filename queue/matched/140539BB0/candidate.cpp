int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond);   // 0x0000000140BC5FB0

struct sub_0000000140539BB0_Node
{
    sub_0000000140539BB0_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};

// Walks the list until a node's key compares equal and returns the link just before it.
// 0x0000000140539BB0
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey)
{
    sub_0000000140539BB0_Node* pPrev = pHead;
    sub_0000000140539BB0_Node* pNode = pHead->pNext;
    if (pNode)
    {
        void* pKey = *ppKey;
        do
        {
            if (!sub_0000000140BC5FB0((const char*)pKey, (const char*)pNode->pKey))
                break;
            pPrev = pNode;
            pNode = pNode->pNext;
        } while (pNode);
    }
    return pPrev;
}
