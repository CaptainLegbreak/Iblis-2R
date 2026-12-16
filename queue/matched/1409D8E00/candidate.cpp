extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Allocator_1409D8E00;
typedef void* (*AllocFn_1409D8E00)(Allocator_1409D8E00* pAllocator, unsigned long long nSize);
struct Allocator_1409D8E00
{
    void* pUnknown;                         // 0x00
    AllocFn_1409D8E00 pfnAlloc;             // 0x08
};
extern Allocator_1409D8E00 g_0000000141EF7148;   // 0x0000000141EF7148

struct State_1409D8E00
{
    Allocator_1409D8E00* pAllocator;        // 0x00
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    int nThird;                             // 0x10
    char aData[0x158 - 0x14];               // 0x14
    unsigned long long nCount;              // 0x158
};
extern State_1409D8E00* g_0000000141EF7038;   // 0x0000000141EF7038

// Allocates the global state block from the allocator, clears it and fills its header; returns 0, or 0x40 when the allocation fails.
// 0x00000001409D8E00
int sub_00000001409D8E00()
{
    State_1409D8E00* pState = (State_1409D8E00*)g_0000000141EF7148.pfnAlloc(&g_0000000141EF7148, sizeof(State_1409D8E00));
    if (pState)
    {
        memset(pState->aData, 0, sizeof pState->aData);
        pState->nCount = 1;
        pState->pAllocator = &g_0000000141EF7148;
        pState->nFirst = 2;
        pState->nSecond = 9;
        pState->nThird = 1;
        g_0000000141EF7038 = pState;
        return 0;
    }
    return 0x40;
}
