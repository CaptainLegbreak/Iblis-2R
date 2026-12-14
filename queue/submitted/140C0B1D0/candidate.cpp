// Pops the top node from a lock-free stack whose head is a {top, tag} pair swapped with a 16-byte compare-exchange;
// the tag goes up on every pop. Returns the node with its link cleared, or null when the stack is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_140C0B1D0
{
    Node_140C0B1D0* pNext;                  // 0x00
};

struct alignas(16) Head_140C0B1D0
{
    Node_140C0B1D0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};

// 0x0000000140C0B1D0
Node_140C0B1D0* sub_0000000140C0B1D0(Head_140C0B1D0* pHead)
{
    Head_140C0B1D0 tCurrent = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tCurrent);
    Head_140C0B1D0 tExpected = tCurrent;
    while (tExpected.pTop)
    {
        if (_InterlockedCompareExchange128((long long volatile*)pHead, tExpected.nTag + 1, (long long)tExpected.pTop->pNext, (long long*)&tExpected))
        {
            tExpected.pTop->pNext = nullptr;
            return tExpected.pTop;
        }
    }
    return nullptr;
}
