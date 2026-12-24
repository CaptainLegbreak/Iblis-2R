
#include <cstring>

struct Allocator_1409661F0;
typedef void* (*AllocFn_1409661F0)(Allocator_1409661F0* pAllocator, unsigned long long nSize);
struct Allocator_1409661F0
{
    void* pUnknown;                         // 0x00
    AllocFn_1409661F0 pfnAlloc;             // 0x08
};
extern Allocator_1409661F0 g_0000000141E07EE0;   // 0x0000000141E07EE0

struct State_1409661F0
{
    Allocator_1409661F0* pAllocator;        // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    int nThird;                             // 0x10
    char aData[0x158 - 0x14];               // 0x14
    unsigned long long nCount;              // 0x158
};
extern State_1409661F0* g_0000000141E07ED8;   // 0x0000000141E07ED8

// Allocates the global state block from the allocator, clears it and fills its header; returns 0, or 0x40 when the allocation fails.
// 0x00000001409661F0
int sub_00000001409661F0()
{
    State_1409661F0* pState = (State_1409661F0*)g_0000000141E07EE0.pfnAlloc(&g_0000000141E07EE0, sizeof(State_1409661F0));
    if (pState)
    {
        memset(pState->aData, 0, sizeof pState->aData);
        pState->nCount = 1;
        pState->pAllocator = &g_0000000141E07EE0;
        pState->nFirst = 2;
        pState->nSecond = 9;
        pState->nThird = 1;
        g_0000000141E07ED8 = pState;
        return 0;
    }
    return 0x40;
}
