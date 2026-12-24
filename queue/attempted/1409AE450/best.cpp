extern "C" void* _InterlockedCompareExchangePointer(void* volatile* pDestination, void* pExchange, void* pComparand);
#pragma intrinsic(_InterlockedCompareExchangePointer)

struct Node_00000001409AE450;

struct Owner_00000001409AE450
{
    char unk0x00[0xE0];
    Node_00000001409AE450* volatile pFree;  // 0xE0
};

struct Node_00000001409AE450
{
    Node_00000001409AE450* pNext;           // 0x00
    Owner_00000001409AE450* pOwner;         // 0x08
    char unk0x10[0x30 - 0x10];
    void* pKey;                             // 0x30
    long long nTime;                        // 0x38
};

inline void Push_00000001409AE450(Node_00000001409AE450* volatile* ppHead, Node_00000001409AE450* pNode)
{
    Node_00000001409AE450* pTop = *ppHead;
    Node_00000001409AE450* pExpected;
    do
    {
        pExpected = pTop;
        pNode->pNext = pExpected;
        pTop = (Node_00000001409AE450*)_InterlockedCompareExchangePointer((void* volatile*)ppHead, pNode, pExpected);
    } while (pTop != pExpected);
}

// 0x00000001409AE450
void sub_00000001409AE450(Node_00000001409AE450* volatile* ppHead, void* pKey, long long nTime)
{
    Node_00000001409AE450* pNode = *ppHead;
    Node_00000001409AE450* pExpected;
    do
    {
        pExpected = pNode;
        if (!pExpected)
            return;
        pNode = (Node_00000001409AE450*)_InterlockedCompareExchangePointer((void* volatile*)ppHead, nullptr, pExpected);
    } while (pNode != pExpected);

    do
    {
        Node_00000001409AE450* pNext = pNode->pNext;
        pNode->pNext = nullptr;
        if (pNode->pKey == pKey && nTime - pNode->nTime >= 0)
        {
            pNode->pKey = nullptr;
            Push_00000001409AE450(&pNode->pOwner->pFree, pNode);
        }
        else
        {
            Push_00000001409AE450(ppHead, pNode);
        }
        pNode = pNext;
    } while (pNode);
}
