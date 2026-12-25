#include <atomic>
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130

// Holds a spin lock while it lives.
struct SpinGuard_1408E0F50
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1408E0F50(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)((void*)p)); }
    __forceinline ~SpinGuard_1408E0F50()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20
struct Handler_1408E0F50
{
    void* pShared;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    bool operator==(const Handler_1408E0F50& t) const { return pShared == t.pShared && pfnCall == t.pfnCall; }
};
struct Event_1408E0F50
{
    char pad00[0x10];
    Handler_1408E0F50* pData;                // 0x10
    unsigned int nSize;                     // 0x18
    unsigned int nCapacity;                 // 0x1C
    long volatile nLock;                    // 0x20
    std::atomic<int> nChanges;                    // 0x24
    char pad28[8];
    void* pWaiter;                          // 0x30
    unsigned int nTimer;                    // 0x38

    unsigned int Find(const Handler_1408E0F50& tHandler) const
    {
        for (unsigned int i = nSize; i;)
        {
            if (pData[--i] == tHandler)
                return i;
        }
        return g_0000000141C48F60;
    }
    void RemoveAt(unsigned int nIndex)
    {
        const unsigned int nNext = nIndex + 1;
        const unsigned int nTail = nSize - nNext;
        if (nTail)
            sub_0000000140776D20(&pData[nIndex], &pData[nNext], nTail * 16ull);
        nSize = nTail + nIndex;
    }
    void Remove(const Handler_1408E0F50& tHandler)
    {
        const unsigned int nIndex = Find(tHandler);
        if (nIndex == g_0000000141C48F60)
            return;
        RemoveAt(nIndex);
        nChanges.store(nChanges.load(std::memory_order_relaxed) + 1, std::memory_order_relaxed);
    }
};
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Event_1408E0F50* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Config_14092DA30;
struct Table_1408BC5C0;
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870
void sub_00000001408BC5C0(Table_1408BC5C0* pTable, unsigned int nTimer);   // 0x00000001408BC5C0
struct Waiter_1408E0F50
{
    char pad00[0x10];
    SharedRef_00000001405A5060 tEvent;      // 0x10
    char pad18[8];
    void* pWaiting;                         // 0x20
    bool bKeep;                             // 0x28
};

// Called when the event fires or the time is up: takes itself off the event, stops the timer and lets the event go.
// 0x00000001408E0F50
void sub_00000001408E0F50(void* pContext)
{
    Waiter_1408E0F50* pThis = static_cast<Waiter_1408E0F50*>(pContext);
    {
        Event_1408E0F50* pEvent = pThis->tEvent.pShared;
        SpinGuard_1408E0F50 tGuard(&pEvent->nLock);
        pEvent->Remove({ pThis, sub_00000001408E0F50 });
    }
    if (pThis->pWaiting)
        sub_00000001408BC5C0(reinterpret_cast<Table_1408BC5C0*>(g_00000001418BE870), pThis->tEvent.pShared->nTimer);
    if (!pThis->bKeep)
    {
        pThis->pWaiting = nullptr;
        pThis->tEvent.pShared->pWaiter = nullptr;
        sub_00000001405AD780(&pThis->tEvent, nullptr);
    }
}
