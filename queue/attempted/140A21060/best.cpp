extern "C" void* _InterlockedCompareExchangePointer(void* volatile* pDestination, void* pExchange, void* pComparand);
#pragma intrinsic(_InterlockedCompareExchangePointer)

struct Node_0000000140A21060;

struct Owner_0000000140A21060
{
    char unk0x00[0xE0];
    Node_0000000140A21060* volatile pFree;  // 0xE0
};

struct Node_0000000140A21060
{
    Node_0000000140A21060* pNext;           // 0x00
    Owner_0000000140A21060* pOwner;         // 0x08
    char unk0x10[0x30 - 0x10];
    void* pKey;                             // 0x30
    long long nTime;                        // 0x38
};

inline void Push_0000000140A21060(Node_0000000140A21060* volatile* ppHead, Node_0000000140A21060* pNode)
{
    Node_0000000140A21060* pTop = *ppHead;
    Node_0000000140A21060* pExpected;
    do
    {
        pExpected = pTop;
        pNode->pNext = pExpected;
        pTop = (Node_0000000140A21060*)_InterlockedCompareExchangePointer((void* volatile*)ppHead, pNode, pExpected);
    } while (pTop != pExpected);
}

// 0x0000000140A21060
void sub_0000000140A21060(Node_0000000140A21060* volatile* ppHead, void* pKey, long long nTime)
{
    Node_0000000140A21060* pNode = *ppHead;
    Node_0000000140A21060* pExpected;
    do
    {
        pExpected = pNode;
        if (!pExpected)
            return;
        pNode = (Node_0000000140A21060*)_InterlockedCompareExchangePointer((void* volatile*)ppHead, nullptr, pExpected);
    } while (pNode != pExpected);

    do
    {
        Node_0000000140A21060* pNext = pNode->pNext;
        pNode->pNext = nullptr;
        if (pNode->pKey == pKey && nTime - pNode->nTime >= 0)
        {
            pNode->pKey = nullptr;
            Push_0000000140A21060(&pNode->pOwner->pFree, pNode);
        }
        else
        {
            Push_0000000140A21060(ppHead, pNode);
        }
        pNode = pNext;
    } while (pNode);
}
