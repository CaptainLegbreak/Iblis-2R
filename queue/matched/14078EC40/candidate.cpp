#include <atomic>
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Node_14078EC40
{
    virtual void Slot0();
    virtual void Release();
    std::atomic<int> nRefs;                 // 0x08
    char aPad0C[4];
    unsigned int nFlags;                    // 0x10
    char aPad14[0x0C];
    std::atomic<Node_14078EC40*> pNext;     // 0x20
};

struct NodeRef_14078EC40
{
    Node_14078EC40* pNode;

    // Takes over a reference that is already counted.
    __forceinline void Attach(Node_14078EC40* pNew)
    {
        Node_14078EC40* pOld = pNode;
        if (pOld && pOld->nRefs-- == 1)
            pOld->Release();
        pNode = pNew;
    }
};

struct Section_14078EC40
{
    char aData[0x28];                       // 0x00

    __forceinline void Enter() { EnterCriticalSection(aData); }
    __forceinline void Leave() { LeaveCriticalSection(aData); }
};
struct Guard_14078EC40
{
    Section_14078EC40* pSection;

    __forceinline Guard_14078EC40(Section_14078EC40& t) : pSection(&t) { pSection->Enter(); }
    __forceinline ~Guard_14078EC40() { pSection->Leave(); }
};

struct Queue_14078EC40
{
    std::atomic<Node_14078EC40*> pTail;     // 0x00
    std::atomic<Node_14078EC40*> pHead;     // 0x08
    std::atomic<int> nCount;                // 0x10
    char aPad14[4];
    Section_14078EC40 tLock;                // 0x18

    __forceinline Node_14078EC40* Unlink(unsigned int nMask)
    {
        Guard_14078EC40 tGuard(tLock);
        Node_14078EC40* pNode = pHead.load(std::memory_order_relaxed);
        if (pNode)
        {
            Node_14078EC40* pPrev = nullptr;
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
                Node_14078EC40* pLast = pTail.load(std::memory_order_relaxed);
                if (pNode == pLast)
                    pTail.store(pPrev, std::memory_order_relaxed);
            }
        }
        Node_14078EC40* pFirst = pHead.load(std::memory_order_relaxed);
        if (!pFirst)
            pTail.store(pFirst, std::memory_order_relaxed);
        return pNode;
    }
    void PopFirstWithout(NodeRef_14078EC40* pResult, unsigned int nMask);
};

// Under the lock, unlinks the first node that has none of the nMask flags, and hands it (with the queue's reference)
// to pResult; pResult ends empty when no node qualifies.
// 0x000000014078EC40
void Queue_14078EC40::PopFirstWithout(NodeRef_14078EC40* pResult, unsigned int nMask)
{
    Node_14078EC40* pNode = Unlink(nMask);
    if (pNode)
    {
        pNode->pNext.store(nullptr, std::memory_order_relaxed);
        nCount.fetch_sub(1);
    }
    pResult->Attach(pNode);
}

