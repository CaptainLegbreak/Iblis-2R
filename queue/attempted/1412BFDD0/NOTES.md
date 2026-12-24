
## 2r-5fe7 (claude), 2026-12-22 12:32:36Z

# 0x1412BFDD0

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x0000000140B911F0, arguments 3 and 4 (counted from 0, r9 and [rsp+0x20]).
Evidence: all ten call sites keep the fifth argument's slot (every frame is 0x10 larger than its locals) and store nothing in it; none sets r9; the callee writes the constants 0x80 (block count) and 0x10 (alignment) into the pool where it takes the block size from r8, so the link put the two constants every caller passes into it; agrees with the proposal for 0x140B9DF70.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
#include <intrin.h>

struct Node_1412BFDD0;

// A tagged pointer updated with 16-byte compare-exchange.
struct Head_1412BFDD0
{
    Node_1412BFDD0* pNode;                  // 0x00
    long long nTag;                         // 0x08
};

inline void Store_1412BFDD0(Head_1412BFDD0* pHead, Node_1412BFDD0* pNode, long long nTag)
{
    Head_1412BFDD0 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pNode, (long long*)&tOld.pNode))
    {
    }
}

struct Node_1412BFDD0
{
    Head_1412BFDD0 tNext;                   // 0x00
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    Node_1412BFDD0() : p10(nullptr), p18(nullptr) {}
};

inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pool_140B911F0;
Pool_140B911F0* sub_0000000140B911F0(Pool_140B911F0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nAlignment, unsigned long long nBlockCount);   // 0x0000000140B911F0
// iblis: differs the alignment and the block count: link-time code generation put the two constants every caller passes into the callee and dropped both arguments, but the last one's slot is still in every caller's frame
struct Pool_140B9FB20 { char c; };
void* sub_0000000140B912B0(Pool_140B9FB20* pPool); // 0x0000000140B912B0

// A lock-free queue (Michael-Scott): head and tail tagged pointers and the node pool.
struct Queue_1412BFDD0
{
    Head_1412BFDD0 tHead;                   // 0x00
    Head_1412BFDD0 tTail;                   // 0x10
    char tPool[0x78];                       // 0x20

    Queue_1412BFDD0(void* pUnused);
};

// Constructor: sets up the 0x20-byte node pool, takes a dummy node and points head and tail at it.
// 0x00000001412BFDD0
Queue_1412BFDD0::Queue_1412BFDD0(void* pUnused)
{
    sub_0000000140B911F0((Pool_140B911F0*)tPool, nullptr, sizeof(Node_1412BFDD0), 0x10, 0x80);
    Node_1412BFDD0* pDummy = new (sub_0000000140B912B0((Pool_140B9FB20*)tPool)) Node_1412BFDD0;
    Store_1412BFDD0(&pDummy->tNext, nullptr, 0);
    Store_1412BFDD0(&tTail, pDummy, 0);
    Store_1412BFDD0(&tHead, pDummy, 0);
}
```
