struct Context_140971B50;

struct Allocator_140971B50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void (*pfnFree)(Allocator_140971B50* pThis, void* pMemory);   // 0x10
};

struct Hooks_140971B50
{
    void* aSlots[3];                        // 0x00
    void (*pfnReset)(Context_140971B50* pContext);   // 0x18
};

struct Handler_140971B50
{
    void* aSlots[9];                        // 0x00
    void (*pfnReset)(Context_140971B50* pContext);   // 0x48
};

struct CFF_FontRec_;
typedef struct CFF_FontRec_* CFF_Font;
void sub_000000014096FCE0(CFF_Font font);   // 0x000000014096FCE0

struct Context_140971B50
{
    char pad000[0x98];                      // 0x000
    Allocator_140971B50* pAllocator;        // 0x098
    char pad0A0[0x2D0 - 0xA0];              // 0x0A0
    Hooks_140971B50* pHooks;                // 0x2D0
    char pad2D8[0x8];                       // 0x2D8
    Handler_140971B50* pHandler;            // 0x2E0
    char pad2E8[0x3A8 - 0x2E8];             // 0x2E8
    void* pState;                           // 0x3A8
    char pad3B0[0x3D0 - 0x3B0];             // 0x3B0
    unsigned long long n3D0;                // 0x3D0
};

// Resets the context: runs the reset hook, releases the state through the context's allocator, runs the handler's reset, clears +0x3D0.
// 0x0000000140971B50
void sub_0000000140971B50(Context_140971B50* pContext)
{
    if (!pContext)
        return;
    Allocator_140971B50* pAllocator = pContext->pAllocator;
    if (pContext->pHooks)
        pContext->pHooks->pfnReset(pContext);
    if (pContext->pState)
    {
        sub_000000014096FCE0((CFF_FontRec_*)pContext->pState);
        if (pContext->pState)
            pAllocator->pfnFree(pAllocator, pContext->pState);
        pContext->pState = nullptr;
    }
    if (pContext->pHandler)
        pContext->pHandler->pfnReset(pContext);
    pContext->n3D0 = 0;
}
