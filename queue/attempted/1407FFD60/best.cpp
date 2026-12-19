extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_1407FFD60
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
    char aPad0C[4];
    unsigned int nFlags;                    // 0x10
    char aPad14[0x0C];
    Node_1407FFD60* pNext;                  // 0x20
};

struct NodeRef_1407FFD60
{
    Node_1407FFD60* pNode;

    // Takes over a reference that is already counted.
    void Attach(Node_1407FFD60* pNew)
    {
        Node_1407FFD60* pOld = pNode;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Release();
        pNode = pNew;
    }
};

struct Queue_1407FFD60
{
    Node_1407FFD60* pTail;                  // 0x00
    Node_1407FFD60* pHead;                  // 0x08
    long volatile nCount;                   // 0x10
    char aPad14[4];
    char aLock[0x28];                       // 0x18

    void PopFirstWithout(NodeRef_1407FFD60* pResult, unsigned int nMask);
};

// Under the lock, unlinks the first node that has none of the nMask flags, and hands it (with the queue's reference)
// to pResult; pResult ends empty when no node qualifies.
// 0x00000001407FFD60
void Queue_1407FFD60::PopFirstWithout(NodeRef_1407FFD60* pResult, unsigned int nMask)
{
    EnterCriticalSection(aLock);
    Node_1407FFD60* pNode = pHead;
    if (pNode)
    {
        Node_1407FFD60* pPrev = nullptr;
        for (; pNode; pPrev = pNode, pNode = pNode->pNext)
        {
            if (!(pNode->nFlags & nMask))
                break;
        }
        if (pNode)
        {
            if (!pPrev)
                pHead = pNode->pNext;
            else
                pPrev->pNext = pNode->pNext;
            if (pNode == pTail)
                pTail = pPrev;
        }
    }
    Node_1407FFD60* pFirst = pHead;
    if (!pFirst)
        pTail = pFirst;
    LeaveCriticalSection(aLock);
    if (pNode)
    {
        pNode->pNext = nullptr;
        _InterlockedExchangeAdd(&nCount, -1);
    }
    pResult->Attach(pNode);
}
