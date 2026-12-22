// iblis: std:c++17
// Hands the pages a command list took to their owners: each goes to the list of pages in flight with the queue and the fence
// value that frees it, or straight back to its owner's free list.
#include <atomic>
struct Page_140A20FD0;
struct PageOwner_140A20FD0
{
    char pad000[0xE0];
    std::atomic<Page_140A20FD0*> pFree;     // 0xE0
};
struct Page_140A20FD0
{
    Page_140A20FD0* pNext;                  // 0x00
    PageOwner_140A20FD0* pOwner;            // 0x08
    char pad010[0x20];
    void* pQueue;                           // 0x30
    unsigned long long nFenceValue;         // 0x38
    char pad040[8];
    int nKind;                              // 0x48
};

__forceinline void Push(std::atomic<Page_140A20FD0*>& rHead, Page_140A20FD0* pPage)
{
    Page_140A20FD0* pOld = rHead.load(std::memory_order_relaxed);
    for (;;)
    {
        pPage->pNext = pOld;
        if (rHead.compare_exchange_weak(pOld, pPage))
            return;
    }
} 
struct PageAllocator_140A364F0
{
    std::atomic<Page_140A20FD0*>* pInFlight;   // 0x00
    Page_140A20FD0* pUsed;                  // 0x08
    Page_140A20FD0* pCurrent;               // 0x10
    void* p18;                              // 0x18

    void sub_0000000140A20FD0(void* pQueue, unsigned long long nValue);
};

// 0x0000000140A20FD0
void PageAllocator_140A364F0::sub_0000000140A20FD0(void* pQueue, unsigned long long nValue)
{
    Page_140A20FD0* pLast = pCurrent;
    if (pLast)
    {
        pLast->pNext = pUsed;
        pUsed = pLast;
        pCurrent = nullptr;
    }
    while (pUsed)
    {
        Page_140A20FD0* pPage = pUsed;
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
