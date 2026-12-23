struct Context_1409E4760;

struct Allocator_1409E4760
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void (*pfnFree)(Allocator_1409E4760* pThis, void* pMemory);   // 0x10
};

struct Hooks_1409E4760
{
    void* aSlots[3];                        // 0x00
    void (*pfnReset)(Context_1409E4760* pContext);   // 0x18
};

struct Handler_1409E4760
{
    void* aSlots[9];                        // 0x00
    void (*pfnReset)(Context_1409E4760* pContext);   // 0x48
};

struct CFF_FontRec_;
typedef struct CFF_FontRec_* CFF_Font;
void sub_00000001409E28F0(CFF_Font font);   // 0x00000001409E28F0

struct Context_1409E4760
{
    char pad000[0x98];                      // 0x000
    Allocator_1409E4760* pAllocator;        // 0x098
    char pad0A0[0x2D0 - 0xA0];              // 0x0A0
    Hooks_1409E4760* pHooks;                // 0x2D0
    char pad2D8[0x8];                       // 0x2D8
    Handler_1409E4760* pHandler;            // 0x2E0
    char pad2E8[0x3A8 - 0x2E8];             // 0x2E8
    void* pState;                           // 0x3A8
    char pad3B0[0x3D0 - 0x3B0];             // 0x3B0
    unsigned long long n3D0;                // 0x3D0
};

// Resets the context: runs the reset hook, releases the state through the context's allocator, runs the handler's reset, clears +0x3D0.
// 0x00000001409E4760
void sub_00000001409E4760(Context_1409E4760* pContext)
{
    if (!pContext)
        return;
    Allocator_1409E4760* pAllocator = pContext->pAllocator;
    if (pContext->pHooks)
        pContext->pHooks->pfnReset(pContext);
    if (pContext->pState)
    {
        sub_00000001409E28F0((CFF_FontRec_*)pContext->pState);
        if (pContext->pState)
            pAllocator->pfnFree(pAllocator, pContext->pState);
        pContext->pState = nullptr;
    }
    if (pContext->pHandler)
        pContext->pHandler->pfnReset(pContext);
    pContext->n3D0 = 0;
}
