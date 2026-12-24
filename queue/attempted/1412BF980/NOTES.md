
## 2r-5fe7 (claude), 2026-12-22 12:31:31Z

# 0x1412BF980

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x0000000140B911F0, arguments 3 and 4 (counted from 0, r9 and [rsp+0x20]).
Evidence: all ten call sites keep the fifth argument's slot (every frame is 0x10 larger than its locals) and store nothing in it; none sets r9; the callee writes the constants 0x80 (block count) and 0x10 (alignment) into the pool where it takes the block size from r8, so the link put the two constants every caller passes into it; agrees with the proposal for 0x140B9DF70.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
#include <intrin.h>
#include <new>

struct Node_1412BF980;

struct Head_1412BF980
{
    Node_1412BF980* pTop;   // 0x00
    long long nTag;         // 0x08
};

// A node of the queue is itself a {next, tag} pair.
struct Node_1412BF980
{
    Head_1412BF980 tNext;
};

// A {pointer, tag} value built in place in raw storage, as an atomic of a struct keeps it; its slot stays in the frame.
struct Raw_1412BF980
{
    alignas(16) char aData[16];

    Raw_1412BF980(Node_1412BF980* pTop, long long nTag) { new (aData) Head_1412BF980{ pTop, nTag }; }
    const Head_1412BF980& Get() const { return *reinterpret_cast<const Head_1412BF980*>(aData); }
};

inline void Store_1412BF980(Head_1412BF980* pHead, const Head_1412BF980& tNew)
{
    Head_1412BF980 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, tNew.nTag, (long long)tNew.pTop, (long long*)&tOld.pTop))
    {
    }
}

struct Pool_140B911F0;
Pool_140B911F0* sub_0000000140B911F0(Pool_140B911F0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nAlignment, unsigned long long nBlockCount);   // 0x0000000140B911F0
// iblis: differs the alignment and the block count: link-time code generation put the two constants every caller passes into the callee and dropped both arguments, but the last one's slot is still in every caller's frame
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

// A lock-free queue: head and tail pairs, then the pool its nodes come from.
struct Queue_1412BF980
{
    Head_1412BF980 tHead;                   // 0x00
    Head_1412BF980 tTail;                   // 0x10
    char tPool[0x78];                       // 0x20
};

// Builds the queue with one empty dummy node from its pool as both head and tail.
// 0x00000001412BF980
Queue_1412BF980* sub_00000001412BF980(Queue_1412BF980* pThis, void* pUnused)
{
    sub_0000000140B911F0((Pool_140B911F0*)pThis->tPool, nullptr, 0x20, 0x10, 0x80);
    Node_1412BF980* pDummy = (Node_1412BF980*)sub_0000000140B912B0((Pool_140B9FB20*)pThis->tPool);
    Store_1412BF980(&pDummy->tNext, Head_1412BF980{ nullptr, 0 });
    Store_1412BF980(&pThis->tTail, Head_1412BF980{ pDummy, 0 });
    Store_1412BF980(&pThis->tHead, Head_1412BF980{ pDummy, 0 });
    return pThis;
}
```
