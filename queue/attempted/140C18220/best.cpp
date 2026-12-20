// Constructor of a lock-free queue: builds its node pool (0x70-byte blocks), takes one node as the dummy, clears
// the dummy's link and points both the tail (+0x10) and head (+0x00) at it, each with a 16-byte compare-exchange.
#include <intrin.h>

struct Node_140C0BEC0;

struct Head_140C0BEC0
{
    Node_140C0BEC0* pTop;   // 0x00
    long long nTag;         // 0x08
};

struct Pool_140C0BEC0;
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize);   // 0x0000000140C0BEC0

struct Obj_140C1A7F0;
struct Node_140C1A7F0;
Node_140C1A7F0* sub_0000000140C1A7F0(Obj_140C1A7F0* pObj);   // 0x0000000140C1A7F0

inline void Store_140C0BEC0(Head_140C0BEC0* pHead, Node_140C0BEC0* pTop, long long nTag)
{
    Head_140C0BEC0 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pTop, (long long*)&tOld.pTop))
    {
    }
}

struct Queue_140C18220
{
    Head_140C0BEC0 tHead;                   // 0x00
    Head_140C0BEC0 tTail;                   // 0x10
    char aPool[0x78];                       // 0x20

    Queue_140C18220(void* pArg);
};

// 0x0000000140C18220
Queue_140C18220::Queue_140C18220(void* pArg)
{
    sub_0000000140C0BEC0(reinterpret_cast<Pool_140C0BEC0*>(aPool), pArg, 0x70);
    Node_140C0BEC0* pDummy = reinterpret_cast<Node_140C0BEC0*>(sub_0000000140C1A7F0(reinterpret_cast<Obj_140C1A7F0*>(this)));
    Store_140C0BEC0(reinterpret_cast<Head_140C0BEC0*>(pDummy), nullptr, 0);
    Store_140C0BEC0(&tTail, pDummy, 0);
    Store_140C0BEC0(&tHead, pDummy, 0);
}
