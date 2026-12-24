// iblis: std:c++17
// Hands the pages a command list took to their owners: each goes to the list of pages in flight with the queue and the fence
// value that frees it, or straight back to its owner's free list.
#include <atomic>
struct Page_1409AE3C0;
struct PageOwner_1409AE3C0
{
    char pad000[0xE0];
    std::atomic<Page_1409AE3C0*> pFree;     // 0xE0
};
struct Page_1409AE3C0
{
    Page_1409AE3C0* pNext;                  // 0x00
    PageOwner_1409AE3C0* pOwner;            // 0x08
    char pad010[0x20];
    void* pQueue;                           // 0x30
    unsigned long long nFenceValue;         // 0x38
    char pad040[8];
    int nKind;                              // 0x48
};

__forceinline void Push(std::atomic<Page_1409AE3C0*>& rHead, Page_1409AE3C0* pPage)
{
    Page_1409AE3C0* pOld = rHead.load(std::memory_order_relaxed);
    for (;;)
    {
        pPage->pNext = pOld;
        if (rHead.compare_exchange_weak(pOld, pPage))
            return;
    }
} 
struct PageAllocator_1409C3800
{
    std::atomic<Page_1409AE3C0*>* pInFlight;   // 0x00
    Page_1409AE3C0* pUsed;                  // 0x08
    Page_1409AE3C0* pCurrent;               // 0x10
    void* p18;                              // 0x18

    void sub_00000001409AE3C0(void* pQueue, unsigned long long nValue);
};

// 0x00000001409AE3C0
void PageAllocator_1409C3800::sub_00000001409AE3C0(void* pQueue, unsigned long long nValue)
{
    Page_1409AE3C0* pLast = pCurrent;
    if (pLast)
    {
        pLast->pNext = pUsed;
        pUsed = pLast;
        pCurrent = nullptr;
    }
    while (pUsed)
    {
        Page_1409AE3C0* pPage = pUsed;
        pUsed = pPage->pNext;
        pPage->pNext = nullptr;
        pPage->pQueue = pQueue;
        pPage->nFenceValue = nValue;
        if (pPage->nKind && pQueue)
            Push(*pInFlight, pPage);
        else
        {
            pPage->pQueue = nullptr;
            Push(pPage->pOwner->pFree, pPage);
        }
    }
}
