#include <dxgi.h>

// A budget override: zero means "use 90% of what the adapter reports".
struct BudgetOverride_1409A5C50
{
    unsigned long long nBudget;
    unsigned long long nReserve;
};

inline void SetBudget_1409A5C50(unsigned long long& nBudget, unsigned long long& nReserve, const unsigned long long& nSize,
                                const BudgetOverride_1409A5C50& tOverride)
{
    if (tOverride.nBudget)
    {
        nBudget = tOverride.nBudget;
        nReserve = tOverride.nReserve;
    }
    else
    {
        nBudget = nSize * 9 / 10;
    }
}

struct MemoryBudget_1409A5C50
{
    unsigned long long nLocal;              // 0x00
    unsigned long long nLocalBudget;        // 0x08
    unsigned long long nLocalReserve;       // 0x10
    unsigned long long nNonLocal;           // 0x18
    unsigned long long nNonLocalBudget;     // 0x20
    unsigned long long nNonLocalReserve;    // 0x28
};

struct Device_1409A5C50
{
    MemoryBudget_1409A5C50 GetMemoryBudget(IDXGIAdapter1* pAdapter, const BudgetOverride_1409A5C50& tLocal,
                                           const BudgetOverride_1409A5C50& tNonLocal, bool bUnifiedMemory);
};

// Reads the adapter's memory sizes and sets each budget from its override, or to 90% of the size.
// 0x00000001409A5C50
MemoryBudget_1409A5C50 Device_1409A5C50::GetMemoryBudget(IDXGIAdapter1* pAdapter, const BudgetOverride_1409A5C50& tLocal,
                                                         const BudgetOverride_1409A5C50& tNonLocal, bool bUnifiedMemory)
{
    MemoryBudget_1409A5C50 tBudget = {};
    DXGI_ADAPTER_DESC1 tDesc;
    pAdapter->GetDesc1(&tDesc);
    if (bUnifiedMemory)
    {
        tBudget.nLocal = tDesc.SharedSystemMemory;
        tBudget.nNonLocal = 0;
    }
    else
    {
        tBudget.nLocal = tDesc.DedicatedVideoMemory;
        tBudget.nNonLocal = tDesc.SharedSystemMemory;
    }
    SetBudget_1409A5C50(tBudget.nLocalBudget, tBudget.nLocalReserve, tBudget.nLocal, tLocal);
    SetBudget_1409A5C50(tBudget.nNonLocalBudget, tBudget.nNonLocalReserve, tBudget.nNonLocal, tNonLocal);
    return tBudget;
}
