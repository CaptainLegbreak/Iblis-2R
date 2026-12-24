#include <intrin.h>
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Node_140B9DF70;
struct Head_140B9DF70
{
    Node_140B9DF70* pNode;                  // 0x00
    long long nTag;                         // 0x08
};

inline void Store_140B9DF70(Head_140B9DF70* pHead, Node_140B9DF70* pNode, long long nTag)
{
    Head_140B9DF70 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pNode, (long long*)&tOld.pNode))
    {
    }
}

struct Value_140BB39A0;
void sub_0000000140BB39A0(Value_140BB39A0* pValue);   // 0x0000000140BB39A0

struct Node_140B9DF70
{
    Head_140B9DF70 tNext;                   // 0x00
    char aValue[0xF0];                      // 0x10

    Node_140B9DF70() { sub_0000000140BB39A0((Value_140BB39A0*)aValue); }
};

struct Pool_140B911F0;
Pool_140B911F0* sub_0000000140B911F0(Pool_140B911F0* pThis, void* pUnused, unsigned long long nBlockSize, unsigned long long nBlockCount, unsigned long long nAlignment);   // 0x0000000140B911F0
// iblis: differs the block count and alignment are arguments (the frame has the fifth one's slot); the link dropped them as every caller passes the same values
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

// A lock-free queue: both ends start at one empty node taken from its own pool.
struct Queue_140B9DF70
{
    Head_140B9DF70 tHead;                   // 0x00
    Head_140B9DF70 tTail;                   // 0x10
    char aPool[0x78];                       // 0x20

    Queue_140B9DF70();
};

// 0x0000000140B9DF70
Queue_140B9DF70::Queue_140B9DF70()
{
    sub_0000000140B911F0((Pool_140B911F0*)aPool, nullptr, 0x100, 0x80, 0x10);
    void* pMemory = sub_0000000140B912B0((Pool_140B9FB20*)aPool);
    Node_140B9DF70* pNode = pMemory ? new (pMemory) Node_140B9DF70 : nullptr;
    Store_140B9DF70(&pNode->tNext, nullptr, 0);
    Store_140B9DF70(&tTail, pNode, 0);
    Store_140B9DF70(&tHead, pNode, 0);
}
