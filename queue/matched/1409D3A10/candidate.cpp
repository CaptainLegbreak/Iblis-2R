// iblis: std:c++17
// Posts an event to a queue's lock-free pending list, reusing a node from its free list when one is there,
// then wakes a thread waiting on the queue.
#include <new>
#include <atomic>
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(void* pConditionVariable);

struct Payload_1409D3A10
{
    unsigned long long aData[11];
};

struct Key_1409D3A10
{
    unsigned char nType;                    // 0x00
    int nValue;                             // 0x04
};

struct Node_1409D3A10
{
    Key_1409D3A10 tKey;                     // 0x00
    void* pContext;                         // 0x08
    Payload_1409D3A10 tPayload;             // 0x10
    Node_1409D3A10* pNext;                  // 0x68

    Node_1409D3A10() : tKey(), pContext(nullptr), tPayload(), pNext(nullptr) {}
};


class IAllocator_1409D3A10
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

struct Queue_1409D3A10
{
    char aUnk00[0x10];
    IAllocator_1409D3A10* pAllocator;       // 0x10
    char aUnk18[0x500 - 0x18];
    std::atomic<Node_1409D3A10*> pPending;  // 0x500
    std::atomic<Node_1409D3A10*> pFree;     // 0x508
    char aUnk510[0x560 - 0x510];
    void* pConditionVariable;               // 0x560
};

inline Node_1409D3A10* PopFree_1409D3A10(Queue_1409D3A10* pQueue, Node_1409D3A10* pHead)
{
    while (pHead && !pQueue->pFree.compare_exchange_weak(pHead, pHead->pNext))
    {
    }
    return pHead;
}

// 0x00000001409D3A10
void sub_00000001409D3A10(Queue_1409D3A10* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_1409D3A10& tPayload)
{
    Node_1409D3A10* pNode;
    do
    {
        pNode = pQueue->pFree.load();
        if (!pNode)
            pNode = new (pQueue->pAllocator->Alloc(sizeof(Node_1409D3A10), 8)) Node_1409D3A10();
        else
            pNode = PopFree_1409D3A10(pQueue, pNode);
    } while (!pNode);
    pNode->tKey.nValue = nValue;
    pNode->pContext = pContext;
    pNode->tKey.nType = nType;
    pNode->tPayload = tPayload;
    Node_1409D3A10* pOld = pQueue->pPending.load();
    pNode->pNext = pOld;
    while (!pQueue->pPending.compare_exchange_weak(pOld, pNode))
        pNode->pNext = pOld;
    WakeConditionVariable(&pQueue->pConditionVariable);
}
