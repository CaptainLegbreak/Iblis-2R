#include <atomic>
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_1407FFD60
{
    virtual void Slot0();
    virtual void Release();
    std::atomic<int> nRefs;                 // 0x08
    char aPad0C[4];
    unsigned int nFlags;                    // 0x10
    char aPad14[0x0C];
    std::atomic<Node_1407FFD60*> pNext;     // 0x20
};

struct NodeRef_1407FFD60
{
    Node_1407FFD60* pNode;

    // Takes over a reference that is already counted.
    __forceinline void Attach(Node_1407FFD60* pNew)
    {
        Node_1407FFD60* pOld = pNode;
        if (pOld && pOld->nRefs-- == 1)
            pOld->Release();
        pNode = pNew;
    }
};

struct Section_1407FFD60
{
    char aData[0x28];                       // 0x00

    __forceinline void Enter() { EnterCriticalSection(aData); }
    __forceinline void Leave() { LeaveCriticalSection(aData); }
};
struct Guard_1407FFD60
{
    Section_1407FFD60* pSection;

    __forceinline Guard_1407FFD60(Section_1407FFD60& t) : pSection(&t) { pSection->Enter(); }
    __forceinline ~Guard_1407FFD60() { pSection->Leave(); }
};

struct Queue_1407FFD60
{
    std::atomic<Node_1407FFD60*> pTail;     // 0x00
    std::atomic<Node_1407FFD60*> pHead;     // 0x08
    std::atomic<int> nCount;                // 0x10
    char aPad14[4];
    Section_1407FFD60 tLock;                // 0x18

    __forceinline Node_1407FFD60* Unlink(unsigned int nMask)
    {
        Guard_1407FFD60 tGuard(tLock);
        Node_1407FFD60* pNode = pHead.load(std::memory_order_relaxed);
        if (pNode)
        {
            Node_1407FFD60* pPrev = nullptr;
            for (; pNode; pPrev = pNode, pNode = pNode->pNext.load(std::memory_order_relaxed))
            {
                if (!(pNode->nFlags & nMask))
                    break;
            }
            if (pNode)
            {
                if (!pPrev)
                    pHead.store(pNode->pNext.load(std::memory_order_relaxed), std::memory_order_relaxed);
                else
                    pPrev->pNext.store(pNode->pNext.load(std::memory_order_relaxed), std::memory_order_relaxed);
                Node_1407FFD60* pLast = pTail.load(std::memory_order_relaxed);
                if (pNode == pLast)
                    pTail.store(pPrev, std::memory_order_relaxed);
            }
        }
        Node_1407FFD60* pFirst = pHead.load(std::memory_order_relaxed);
        if (!pFirst)
            pTail.store(pFirst, std::memory_order_relaxed);
        return pNode;
    }
    void PopFirstWithout(NodeRef_1407FFD60* pResult, unsigned int nMask);
};

// Under the lock, unlinks the first node that has none of the nMask flags, and hands it (with the queue's reference)
// to pResult; pResult ends empty when no node qualifies.
// 0x00000001407FFD60
void Queue_1407FFD60::PopFirstWithout(NodeRef_1407FFD60* pResult, unsigned int nMask)
{
    Node_1407FFD60* pNode = Unlink(nMask);
    if (pNode)
    {
        pNode->pNext.store(nullptr, std::memory_order_relaxed);
        nCount.fetch_sub(1);
    }
    pResult->Attach(pNode);
}

