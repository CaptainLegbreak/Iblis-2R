// iblis: std:c++17
// pm_dx12::CmdQueueImpl<ComputeCmdQueueTraits>::FlushInternal: submits what was recorded, signals the queue's fence and
// hands the value to everything that waits for it. A failure, kept from recording or new, becomes an error result.
#include <atomic>

struct ErrorInfo_0000000140A2C2B0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_0000000140A2C2B0() : nKind(0), nFlag(0), nValue(0) {}
};

struct Fence_140A364F0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual unsigned long long GetCompletedValue();   // 0x40
};
struct CommandQueue_140A364F0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual int Signal(Fence_140A364F0* pFence, unsigned long long nValue);   // 0x70
};

struct CmdQueue_140A364F0;
// Pages in use, each with the queue and the fence value it waits for.
struct PageList_140A364F0
{
    void* p00;
    void sub_0000000140A21060(void* pQueue, unsigned long long nValue);   // 0x0000000140A21060
};
namespace
{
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

    __declspec(noinline) void sub_0000000140A20FD0(void* pQueue, unsigned long long nValue);
};

// Defined here with its body: the link saw that it leaves its arguments' registers alone.
// 0x0000000140A20FD0
__declspec(noinline) void PageAllocator_140A364F0::sub_0000000140A20FD0(void* pQueue, unsigned long long nValue)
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
}

struct Device_140A364F0
{
    char pad000[0x4D0];
    PageList_140A364F0 tPages;              // 0x4D0

    ErrorInfo_0000000140A2C2B0 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    void sub_0000000140A2B2E0();   // 0x0000000140A2B2E0
};
struct CmdList_140A364F0
{
    char pad000[0x98];
    PageAllocator_140A364F0 tFirst;         // 0x98
    PageAllocator_140A364F0 tSecond;        // 0xB8
};
struct Marker_140A364F0
{
    char pad000[0x18];
    unsigned long long nFenceValue;         // 0x18
};
struct Submitter_0000000140A360E0;
void sub_0000000140A360E0(Submitter_0000000140A360E0* pThis);   // 0x0000000140A360E0

struct CmdQueue_140A364F0
{
    char pad000[0x20];
    Device_140A364F0* pDevice;              // 0x20
    char pad028[8];
    CommandQueue_140A364F0* pCommandQueue;  // 0x30
    char pad038[8];
    Fence_140A364F0* pFence;                // 0x40
    char pad048[8];
    unsigned long long nFenceValue;         // 0x50
    void* pLists;                           // 0x58
    unsigned long long nLists;              // 0x60
    char pad068[8];
    void* pFences;                          // 0x70
    unsigned long long nPending;            // 0x78
    char pad080[8];
    CmdList_140A364F0** ppCmdLists;         // 0x88
    unsigned long long nCmdLists;           // 0x90
    char pad098[8];
    Marker_140A364F0* pMarker;              // 0xA0
    int nError;                             // 0xA8
    const char* szFailedCall;               // 0xB0

    ErrorInfo_0000000140A2C2B0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2C2B0 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    ErrorInfo_0000000140A2C2B0 FlushInternal();
};

// Forgets what was recorded, however the flush ends.
struct Reset_140A364F0
{
    CmdQueue_140A364F0* p;
    ~Reset_140A364F0()
    {
        p->nLists = 0;
        p->nPending = 0;
        p->nCmdLists = 0;
        p->pMarker = nullptr;
        p->nError = 0;
        p->szFailedCall = nullptr;
    }
};

// 0x0000000140A364F0
ErrorInfo_0000000140A2C2B0 CmdQueue_140A364F0::FlushInternal()
{
    Reset_140A364F0 tReset = { this };
    if (nError < 0)
    {
        ErrorInfo_0000000140A2C2B0 tInfo = pDevice->sub_0000000140A222E0(nError);
        return sub_0000000140A15620(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FlushInternal", tInfo, "%s Failed", szFailedCall);
    }
    sub_0000000140A360E0((Submitter_0000000140A360E0*)this);
    Fence_140A364F0* pQueueFence = pFence;
    const unsigned long long nValue = ++nFenceValue;
    if (pMarker)
        pMarker->nFenceValue = nValue;
    const unsigned long long nCompleted = pQueueFence->GetCompletedValue();
    pDevice->tPages.sub_0000000140A21060(this, nCompleted);
    const int hResult = pCommandQueue->Signal(pQueueFence, nValue);
    if (hResult < 0)
    {
        ErrorInfo_0000000140A2C2B0 tInfo = pDevice->sub_0000000140A222E0(hResult);
        return sub_0000000140A15620(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FlushInternal", tInfo, "Signal Failed");
    }
    CmdList_140A364F0** ppEnd = ppCmdLists + nCmdLists;
    for (CmdList_140A364F0** pp = ppCmdLists; pp != ppEnd; ++pp)
    {
        CmdList_140A364F0* pList = *pp;
        pList->tFirst.sub_0000000140A20FD0(this, nValue);
        pList->tSecond.sub_0000000140A20FD0(this, nValue);
    }
    pDevice->sub_0000000140A2B2E0();
    return ErrorInfo_0000000140A2C2B0();
}
