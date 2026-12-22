#include <intrin.h>
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Node_140C18C40;
struct Head_140C18C40
{
    Node_140C18C40* pNode;                  // 0x00
    long long nTag;                         // 0x08
};

inline void Store_140C18C40(Head_140C18C40* pHead, Node_140C18C40* pNode, long long nTag)
{
    Head_140C18C40 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pNode, (long long*)&tOld.pNode))
    {
    }
}

struct Value_140C2E8F0;
void sub_0000000140C2E8F0(Value_140C2E8F0* pValue);   // 0x0000000140C2E8F0

struct Node_140C18C40
{
    Head_140C18C40 tNext;                   // 0x00
    char aValue[0xF0];                      // 0x10

    Node_140C18C40() { sub_0000000140C2E8F0((Value_140C2E8F0*)aValue); }
};

struct Pool_140C0BEC0;
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nBlockCount, unsigned long long nAlignment);   // 0x0000000140C0BEC0
// iblis: differs the block count and alignment are arguments (the frame has the fifth one's slot); the link dropped them as every caller passes the same values
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

// A lock-free queue: both ends start at one empty node taken from its own pool.
struct Queue_140C18C40
{
    Head_140C18C40 tHead;                   // 0x00
    Head_140C18C40 tTail;                   // 0x10
    char aPool[0x78];                       // 0x20

    Queue_140C18C40();
};

// 0x0000000140C18C40
Queue_140C18C40::Queue_140C18C40()
{
    sub_0000000140C0BEC0((Pool_140C0BEC0*)aPool, nullptr, 0x100, 0x80, 0x10);
    void* pMemory = sub_0000000140C0BF80((Pool_140C1A7F0*)aPool);
    Node_140C18C40* pNode = pMemory ? new (pMemory) Node_140C18C40 : nullptr;
    Store_140C18C40(&pNode->tNext, nullptr, 0);
    Store_140C18C40(&tTail, pNode, 0);
    Store_140C18C40(&tHead, pNode, 0);
}
