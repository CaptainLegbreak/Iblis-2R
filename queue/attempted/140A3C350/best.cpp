#include <dxgi1_4.h>

struct BudgetOverride_140A18860
{
    unsigned long long nBudget;
    unsigned long long nReserve;
};

struct MemoryBudget_140A18860
{
    unsigned long long nLocal;              // 0x00
    unsigned long long nLocalBudget;        // 0x08
    unsigned long long nLocalReserve;       // 0x10
    unsigned long long nNonLocal;           // 0x18
    unsigned long long nNonLocalBudget;     // 0x20
    unsigned long long nNonLocalReserve;    // 0x28
};

// The adapters a device was created on.
struct Adapters_140A3C350
{
    IDXGIAdapter1* pAdapter;                // 0x00
    void* pUnknown08;                       // 0x08
    IDXGIAdapter3* pAdapter3;               // 0x10 null before Windows 10
};

class Device_140A18860
{
public:
    MemoryBudget_140A18860 GetMemoryBudget(IDXGIAdapter1* pAdapter, const BudgetOverride_140A18860& tLocal,
                                           const BudgetOverride_140A18860& tNonLocal, bool bUnifiedMemory);   // 0x0000000140A18860

    MemoryBudget_140A18860 QueryMemoryBudget(const Adapters_140A3C350* pAdapters, bool bUnifiedMemory);
};

// The memory budget from what DXGI reports for the local and non-local segments (zero where it can't say).
// 0x0000000140A3C350
MemoryBudget_140A18860 Device_140A18860::QueryMemoryBudget(const Adapters_140A3C350* pAdapters, bool bUnifiedMemory)
{
    DXGI_QUERY_VIDEO_MEMORY_INFO tLocal = {};
    DXGI_QUERY_VIDEO_MEMORY_INFO tNonLocal = {};
    if (pAdapters->pAdapter3)
    {
        pAdapters->pAdapter3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &tLocal);
        pAdapters->pAdapter3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &tNonLocal);
    }
    return GetMemoryBudget(pAdapters->pAdapter, *(const BudgetOverride_140A18860*)&tLocal,
                           *(const BudgetOverride_140A18860*)&tNonLocal, bUnifiedMemory);
}
