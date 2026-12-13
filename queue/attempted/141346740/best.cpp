// 0x0000000141346740  lane 2r-djd1
// Drains a lock-free queue, then takes the 128-bit head at 0x10 atomically; if its first half is set, hands it to
// the member at 0x30, and finally destroys the member at 0x20.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
    long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Item_141346740 { void* pValue; };

struct Queue_141346740
{
    unsigned char pad00[0x10];
    __declspec(align(16)) long long volatile aHead[2];   // 0x10
    unsigned char aMember20[0x10];          // 0x20
    unsigned char aMember30[0x10];          // 0x30
};

bool sub_0000000141346940(Queue_141346740* pQueue, Item_141346740* pItem);   // 0x0000000141346940
void sub_0000000140C0C2C0(void* pMember, long long nValue);   // 0x0000000140C0C2C0
void sub_0000000140C0AF10(void* pMember);   // 0x0000000140C0AF10

// 0x0000000141346740
void sub_0000000141346740(Queue_141346740* pQueue)
{
    Item_141346740 tItem;
    while (sub_0000000141346940(pQueue, &tItem))
        ;
    long long aHead[2] = { 0, 0 };
    _InterlockedCompareExchange128(pQueue->aHead, 0, 0, aHead);
    if (aHead[0])
        sub_0000000140C0C2C0(pQueue->aMember30, aHead[0]);
    sub_0000000140C0AF10(pQueue->aMember20);
}
