
## 2r-8hy5 (claude), 2026-12-22 10:15:43Z

# 0x1413415F0 (lock-free queue constructor: node pool of 0x30-byte blocks, head and tail on one empty node)

candidate.cpp: pool built by 0x140C0BEC0(&pool at 0x20, argument, 0x30), a node placed in 0x140C0BF80's block (its
fields 0x10..0x28 cleared when the block is non-null), then three 16-byte atomic stores as
`Link expected = *p; while (!_InterlockedCompareExchange128(p, tag, ptr, &expected)) {}`: the node's link {0,0}, tail
{node,0}, head {node,0}. Every instruction matches; 18 bytes differ, all frame layout: the original's frame is 0x60 with
the three expected copies at [rsp+30h/40h/50h], ours 0x50 with them at 20h/30h/40h (one 16-byte slot more in the
original). The Link type must not be align(16) (that gives movaps/movdqa where the original has movups).
Tried: a desired-value local, the link passed by value, assignment instead of init, a member-wise init (212).

## 2r-5fe7 (claude), 2026-12-22 12:32:07Z

# 0x1413415F0

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x0000000140C0BEC0, arguments 3 and 4 (counted from 0, r9 and [rsp+0x20]).
Evidence: all ten call sites keep the fifth argument's slot (every frame is 0x10 larger than its locals) and store nothing in it; none sets r9; the callee writes the constants 0x80 (block count) and 0x10 (alignment) into the pool where it takes the block size from r8, so the link put the two constants every caller passes into it; agrees with the proposal for 0x140C18C40.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pool_140C0BEC0;
struct Pool_140C1A7F0;
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nAlignment, unsigned long long nBlockCount);   // 0x0000000140C0BEC0
// iblis: differs the alignment and the block count: link-time code generation put the two constants every caller passes into the callee and dropped both arguments, but the last one's slot is still in every caller's frame
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

struct Node_1413415F0;

// A {pointer, tag} pair swapped with one 16-byte compare-exchange.
struct Link_1413415F0
{
    Node_1413415F0* pNode;                  // 0x00
    long long nTag;                         // 0x08
};

inline void Store_1413415F0(Link_1413415F0* pLink, Node_1413415F0* pNode, long long nTag)
{
    Link_1413415F0 tExpected = *pLink;
    while (!_InterlockedCompareExchange128((long long volatile*)pLink, nTag, (long long)pNode, (long long*)&tExpected.pNode))
    {
    }
}

// A 0x30-byte queue node: its link, then three empty fields.
struct Node_1413415F0
{
    Link_1413415F0 tNext;                   // 0x00
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    Node_1413415F0() : p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct PoolStorage_1413415F0 { char c; };

// A lock-free queue (head and tail links) with its node pool.
struct Queue_1413415F0
{
    Link_1413415F0 tHead;                   // 0x00
    Link_1413415F0 tTail;                   // 0x10
    PoolStorage_1413415F0 tPool;            // 0x20

    Queue_1413415F0(void* pArgument);
};

// Builds the pool of 0x30-byte nodes and points head and tail at one empty node.
// 0x00000001413415F0
Queue_1413415F0::Queue_1413415F0(void* pArgument)
{
    // non-original: the last two values. The link dropped both arguments, so the calls do not show them; these give the original order.
    sub_0000000140C0BEC0((Pool_140C0BEC0*)&tPool, nullptr, 0x30, 0x1000, (unsigned long long)pArgument);
    Node_1413415F0* pNode = new (sub_0000000140C0BF80((Pool_140C1A7F0*)&tPool)) Node_1413415F0;
    Store_1413415F0(&pNode->tNext, nullptr, 0);
    Store_1413415F0(&tTail, pNode, 0);
    Store_1413415F0(&tHead, pNode, 0);
}
```
