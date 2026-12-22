
## 2r-5fe7 (claude), 2026-12-22 12:31:31Z

# 0x141346670

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x0000000140C0BEC0, arguments 3 and 4 (counted from 0, r9 and [rsp+0x20]).
Evidence: all ten call sites keep the fifth argument's slot (every frame is 0x10 larger than its locals) and store nothing in it; none sets r9; the callee writes the constants 0x80 (block count) and 0x10 (alignment) into the pool where it takes the block size from r8, so the link put the two constants every caller passes into it; agrees with the proposal for 0x140C18C40.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
#include <intrin.h>
#include <new>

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

// A {pointer, tag} value built in place in raw storage, as an atomic of a struct keeps it; its slot stays in the frame.
struct Raw_141346670
{
    alignas(16) char aData[16];

    Raw_141346670(Node_141346670* pTop, long long nTag) { new (aData) Head_141346670{ pTop, nTag }; }
    const Head_141346670& Get() const { return *reinterpret_cast<const Head_141346670*>(aData); }
};

inline void Store_141346670(Head_141346670* pHead, const Head_141346670& tNew)
{
    Head_141346670 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, tNew.nTag, (long long)tNew.pTop, (long long*)&tOld.pTop))
    {
    }
}

struct Pool_140C0BEC0;
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nAlignment, unsigned long long nBlockCount);   // 0x0000000140C0BEC0
// iblis: differs the alignment and the block count: link-time code generation put the two constants every caller passes into the callee and dropped both arguments, but the last one's slot is still in every caller's frame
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
    sub_0000000140C0BEC0((Pool_140C0BEC0*)pThis->tPool, nullptr, 0x20, 0x10, 0x80);
    Node_141346670* pDummy = (Node_141346670*)sub_0000000140C0BF80((Pool_140C1A7F0*)pThis->tPool);
    Store_141346670(&pDummy->tNext, Head_141346670{ nullptr, 0 });
    Store_141346670(&pThis->tTail, Head_141346670{ pDummy, 0 });
    Store_141346670(&pThis->tHead, Head_141346670{ pDummy, 0 });
    return pThis;
}
```
