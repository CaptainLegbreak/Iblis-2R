#include <dxgi1_4.h>

struct BudgetOverride_1409A5C50
{
    unsigned long long nBudget;
    unsigned long long nReserve;
};

struct MemoryBudget_1409A5C50
{
    unsigned long long nLocal;              // 0x00
    unsigned long long nLocalBudget;        // 0x08
    unsigned long long nLocalReserve;       // 0x10
    unsigned long long nNonLocal;           // 0x18
    unsigned long long nNonLocalBudget;     // 0x20
    unsigned long long nNonLocalReserve;    // 0x28
};

// The adapters a device was created on.
struct Adapters_1409C9660
{
    IDXGIAdapter1* pAdapter;                // 0x00
    void* pUnknown08;                       // 0x08
    IDXGIAdapter3* pAdapter3;               // 0x10 null before Windows 10
};

class Device_1409A5C50
{
public:
    MemoryBudget_1409A5C50 GetMemoryBudget(IDXGIAdapter1* pAdapter, const BudgetOverride_1409A5C50& tLocal,
                                           const BudgetOverride_1409A5C50& tNonLocal, bool bUnifiedMemory);   // 0x00000001409A5C50

    MemoryBudget_1409A5C50 QueryMemoryBudget(const Adapters_1409C9660* pAdapters, bool bUnifiedMemory);
};

// The memory budget from what DXGI reports for the local and non-local segments (zero where it can't say).
// 0x00000001409C9660
MemoryBudget_1409A5C50 Device_1409A5C50::QueryMemoryBudget(const Adapters_1409C9660* pAdapters, bool bUnifiedMemory)
{
    DXGI_QUERY_VIDEO_MEMORY_INFO tLocal = {};
    DXGI_QUERY_VIDEO_MEMORY_INFO tNonLocal = {};
    if (pAdapters->pAdapter3)
    {
        pAdapters->pAdapter3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &tLocal);
        pAdapters->pAdapter3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &tNonLocal);
    }
    return GetMemoryBudget(pAdapters->pAdapter, *(const BudgetOverride_1409A5C50*)&tLocal,
                           *(const BudgetOverride_1409A5C50*)&tNonLocal, bUnifiedMemory);
}
