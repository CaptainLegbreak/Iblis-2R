// Constructor of a lock-free queue: builds its node pool (0x70-byte blocks), takes one node as the dummy, clears
// the dummy's link and points both the tail (+0x10) and head (+0x00) at it, each with a 16-byte compare-exchange.
#include <intrin.h>

struct Node_140B911F0;

struct Head_140B911F0
{
    Node_140B911F0* pTop;   // 0x00
    long long nTag;         // 0x08
};

struct Pool_140B911F0;
Pool_140B911F0* sub_0000000140B911F0(Pool_140B911F0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nAlignment, unsigned long long nBlockCount);   // 0x0000000140B911F0
// iblis: differs the alignment and the block count: link-time code generation put the two constants every caller passes into the callee and dropped both arguments, but the last one's slot is still in every caller's frame

struct Obj_140B9FB20;
struct Node_140B9FB20;
Node_140B9FB20* sub_0000000140B9FB20(Obj_140B9FB20* pObj);   // 0x0000000140B9FB20

inline void Store_140B911F0(Head_140B911F0* pHead, Node_140B911F0* pTop, long long nTag)
{
    Head_140B911F0 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pTop, (long long*)&tOld.pTop))
    {
    }
}

struct Queue_140B9D550
{
    Head_140B911F0 tHead;                   // 0x00
    Head_140B911F0 tTail;                   // 0x10
    char aPool[0x78];                       // 0x20

    Queue_140B9D550(void* pArg);
};

// 0x0000000140B9D550
Queue_140B9D550::Queue_140B9D550(void* pArg)
{
    // non-original: the last two values. The link dropped both arguments, so the calls do not show them; these give the original order.
    sub_0000000140B911F0(reinterpret_cast<Pool_140B911F0*>(aPool), nullptr, 0x70, 0x1000, (unsigned long long)pArg);
    Node_140B911F0* pDummy = reinterpret_cast<Node_140B911F0*>(sub_0000000140B9FB20(reinterpret_cast<Obj_140B9FB20*>(this)));
    Store_140B911F0(reinterpret_cast<Head_140B911F0*>(pDummy), nullptr, 0);
    Store_140B911F0(&tTail, pDummy, 0);
    Store_140B911F0(&tHead, pDummy, 0);
}
