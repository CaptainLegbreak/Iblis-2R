// 0x0000000140C0C2C0  pushes a node on a lock-free stack whose head is a {top, tag} pair swapped with one 16-byte
// compare-exchange: reads the head atomically, links the node to the top and retries until it swaps in
// {node, tag + 1}.

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_140C0C2C0
{
    Node_140C0C2C0* pNext;   // 0x00
};

struct __declspec(align(16)) Head_140C0C2C0
{
    Node_140C0C2C0* pTop;   // 0x00
    long long nTag;   // 0x08
};

inline Head_140C0C2C0 Load_140C0C2C0(Head_140C0C2C0* pHead)
{
    Head_140C0C2C0 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead;
}

// 0x0000000140C0C2C0
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode)
{
    Head_140C0C2C0 tOld = Load_140C0C2C0(pHead);
    do
    {
        pNode->pNext = tOld.pTop;
    } while (!_InterlockedCompareExchange128((long long volatile*)pHead, tOld.nTag + 1, (long long)pNode, (long long*)&tOld.pTop));
}
