#include <intrin.h>

struct Node_141346670;

struct Head_141346670
{
    Node_141346670* pTop;   // 0x00
    long long nTag;         // 0x08
};

// A node of the queue is itself a {next, tag} pair.
struct Node_141346670
{
    Head_141346670 tNext;
};

inline void Store_141346670(Head_141346670* pHead, const Head_141346670& tNew)
{
    Head_141346670 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, tNew.nTag, (long long)tNew.pTop, (long long*)&tOld.pTop))
    {
    }
}

struct Pool_140C0BEC0;
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize);   // 0x0000000140C0BEC0
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

// A lock-free queue: head and tail pairs, then the pool its nodes come from.
struct Queue_141346670
{
    Head_141346670 tHead;                   // 0x00
    Head_141346670 tTail;                   // 0x10
    char tPool[0x78];                       // 0x20
};

// Builds the queue with one empty dummy node from its pool as both head and tail.
// 0x0000000141346670
Queue_141346670* sub_0000000141346670(Queue_141346670* pThis, void* pUnused)
{
    sub_0000000140C0BEC0((Pool_140C0BEC0*)pThis->tPool, pUnused, 0x20);
    Node_141346670* pDummy = (Node_141346670*)sub_0000000140C0BF80((Pool_140C1A7F0*)pThis->tPool);
    Store_141346670(&pDummy->tNext, Head_141346670{ nullptr, 0 });
    Head_141346670 tDummy = { pDummy, 0 };
    Store_141346670(&pThis->tTail, tDummy);
    Store_141346670(&pThis->tHead, tDummy);
    return pThis;
}
