// iblis: std:c++17
// Posts an event to a queue's lock-free pending list, reusing a node from its free list when one is there,
// then wakes a thread waiting on the queue.
#include <new>
#include <atomic>
extern "C" __declspec(dllimport) void __stdcall WakeConditionVariable(void* pConditionVariable);

struct Payload_140A46700
{
    unsigned long long aData[11];
};

struct Key_140A46700
{
    unsigned char nType;                    // 0x00
    int nValue;                             // 0x04
};

struct Node_140A46700
{
    Key_140A46700 tKey;                     // 0x00
    void* pContext;                         // 0x08
    Payload_140A46700 tPayload;             // 0x10
    Node_140A46700* pNext;                  // 0x68

    Node_140A46700() : tKey(), pContext(nullptr), tPayload(), pNext(nullptr) {}
};


class IAllocator_140A46700
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

struct Queue_140A46700
{
    char aUnk00[0x10];
    IAllocator_140A46700* pAllocator;       // 0x10
    char aUnk18[0x500 - 0x18];
    std::atomic<Node_140A46700*> pPending;  // 0x500
    std::atomic<Node_140A46700*> pFree;     // 0x508
    char aUnk510[0x560 - 0x510];
    void* pConditionVariable;               // 0x560
};

inline Node_140A46700* PopFree_140A46700(Queue_140A46700* pQueue, Node_140A46700* pHead)
{
    while (pHead && !pQueue->pFree.compare_exchange_weak(pHead, pHead->pNext))
    {
    }
    return pHead;
}

// 0x0000000140A46700
void sub_0000000140A46700(Queue_140A46700* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_140A46700& tPayload)
{
    Node_140A46700* pNode;
    do
    {
        pNode = pQueue->pFree.load();
        if (!pNode)
            pNode = new (pQueue->pAllocator->Alloc(sizeof(Node_140A46700), 8)) Node_140A46700();
        else
            pNode = PopFree_140A46700(pQueue, pNode);
    } while (!pNode);
    pNode->tKey.nValue = nValue;
    pNode->pContext = pContext;
    pNode->tKey.nType = nType;
    pNode->tPayload = tPayload;
    Node_140A46700* pOld = pQueue->pPending.load();
    pNode->pNext = pOld;
    while (!pQueue->pPending.compare_exchange_weak(pOld, pNode))
        pNode->pNext = pOld;
    WakeConditionVariable(&pQueue->pConditionVariable);
}
