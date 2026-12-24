// iblis: std:c++17
// pm_dx12::CmdQueueImpl<ComputeCmdQueueTraits>::FlushInternal: submits what was recorded, signals the queue's fence and
// hands the value to everything that waits for it. A failure, kept from recording or new, becomes an error result.
#include <atomic>

struct ErrorInfo_00000001409B96A0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_00000001409B96A0() : nKind(0), nFlag(0), nValue(0) {}
};

struct Fence_1409C3800
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual unsigned long long GetCompletedValue();   // 0x40
};
struct CommandQueue_1409C3800
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual int Signal(Fence_1409C3800* pFence, unsigned long long nValue);   // 0x70
};

struct CmdQueue_1409C3800;
// Pages in use, each with the queue and the fence value it waits for.
struct PageList_1409C3800
{
    void* p00;
    void sub_00000001409AE450(void* pQueue, unsigned long long nValue);   // 0x00000001409AE450
};
namespace
{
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

    __declspec(noinline) void sub_00000001409AE3C0(void* pQueue, unsigned long long nValue);
};

// Defined here with its body: the link saw that it leaves its arguments' registers alone.
// 0x00000001409AE3C0
__declspec(noinline) void PageAllocator_1409C3800::sub_00000001409AE3C0(void* pQueue, unsigned long long nValue)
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
}

struct Device_1409C3800
{
    char pad000[0x4D0];
    PageList_1409C3800 tPages;              // 0x4D0

    ErrorInfo_00000001409B96A0 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    void sub_00000001409B86D0();   // 0x00000001409B86D0
};
struct CmdList_1409C3800
{
    char pad000[0x98];
    PageAllocator_1409C3800 tFirst;         // 0x98
    PageAllocator_1409C3800 tSecond;        // 0xB8
};
struct Marker_1409C3800
{
    char pad000[0x18];
    unsigned long long nFenceValue;         // 0x18
};
struct Submitter_00000001409C33F0;
void sub_00000001409C33F0(Submitter_00000001409C33F0* pThis);   // 0x00000001409C33F0

struct CmdQueue_1409C3800
{
    char pad000[0x20];
    Device_1409C3800* pDevice;              // 0x20
    char pad028[8];
    CommandQueue_1409C3800* pCommandQueue;  // 0x30
    char pad038[8];
    Fence_1409C3800* pFence;                // 0x40
    char pad048[8];
    unsigned long long nFenceValue;         // 0x50
    void* pLists;                           // 0x58
    unsigned long long nLists;              // 0x60
    char pad068[8];
    void* pFences;                          // 0x70
    unsigned long long nPending;            // 0x78
    char pad080[8];
    CmdList_1409C3800** ppCmdLists;         // 0x88
    unsigned long long nCmdLists;           // 0x90
    char pad098[8];
    Marker_1409C3800* pMarker;              // 0xA0
    int nError;                             // 0xA8
    const char* szFailedCall;               // 0xB0

    ErrorInfo_00000001409B96A0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409B96A0 tInfo, const char* szWhat, ...);   // 0x00000001409A2A10
    ErrorInfo_00000001409B96A0 FlushInternal();
};

// Forgets what was recorded, however the flush ends.
struct Reset_1409C3800
{
    CmdQueue_1409C3800* p;
    ~Reset_1409C3800()
    {
        p->nLists = 0;
        p->nPending = 0;
        p->nCmdLists = 0;
        p->pMarker = nullptr;
        p->nError = 0;
        p->szFailedCall = nullptr;
    }
};

// 0x00000001409C3800
ErrorInfo_00000001409B96A0 CmdQueue_1409C3800::FlushInternal()
{
    Reset_1409C3800 tReset = { this };
    if (nError < 0)
    {
        ErrorInfo_00000001409B96A0 tInfo = pDevice->sub_00000001409AF6D0(nError);
        return sub_00000001409A2A10(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FlushInternal", tInfo, "%s Failed", szFailedCall);
    }
    sub_00000001409C33F0((Submitter_00000001409C33F0*)this);
    Fence_1409C3800* pQueueFence = pFence;
    const unsigned long long nValue = ++nFenceValue;
    if (pMarker)
        pMarker->nFenceValue = nValue;
    const unsigned long long nCompleted = pQueueFence->GetCompletedValue();
    pDevice->tPages.sub_00000001409AE450(this, nCompleted);
    const int hResult = pCommandQueue->Signal(pQueueFence, nValue);
    if (hResult < 0)
    {
        ErrorInfo_00000001409B96A0 tInfo = pDevice->sub_00000001409AF6D0(hResult);
        return sub_00000001409A2A10(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FlushInternal", tInfo, "Signal Failed");
    }
    CmdList_1409C3800** ppEnd = ppCmdLists + nCmdLists;
    for (CmdList_1409C3800** pp = ppCmdLists; pp != ppEnd; ++pp)
    {
        CmdList_1409C3800* pList = *pp;
        pList->tFirst.sub_00000001409AE3C0(this, nValue);
        pList->tSecond.sub_00000001409AE3C0(this, nValue);
    }
    pDevice->sub_00000001409B86D0();
    return ErrorInfo_00000001409B96A0();
}
