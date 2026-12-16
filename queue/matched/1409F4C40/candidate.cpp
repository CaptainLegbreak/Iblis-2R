struct Allocator_1409F4C40
{
    void* p00;                                                          // 0x00
    void* p08;                                                          // 0x08
    void (*pfnFree)(Allocator_1409F4C40* pAllocator, void* pMemory);    // 0x10
};

struct State_1409F4C40
{
    unsigned char aData[0x28];
};

struct Target_1409F4C40
{
    unsigned char aUnknown00[0x98];
    State_1409F4C40 tState;                 // 0x98
};

struct Context_1409F4C40
{
    Allocator_1409F4C40* pAllocator;        // 0x000
    void* p08;                              // 0x008
    Target_1409F4C40* pTarget;              // 0x010
    void* p18;                              // 0x018
    State_1409F4C40* pState;                // 0x020
    unsigned char aUnknown28[0x730 - 0x28];
    void* pUserData;                        // 0x730
    void (*pfnRelease)(void* pUserData);    // 0x738
};

// Hands the saved state back to the target, then releases and frees the user data.
// 0x00000001409F4C40
void sub_00000001409F4C40(Context_1409F4C40* pContext)
{
    Allocator_1409F4C40* pAllocator = pContext->pAllocator;
    if (pContext->pTarget)
    {
        pContext->pTarget->tState = *pContext->pState;
    }

    if (pContext->pfnRelease)
    {
        pContext->pfnRelease(pContext->pUserData);
        if (pContext->pUserData)
        {
            pAllocator->pfnFree(pAllocator, pContext->pUserData);
        }
        pContext->pUserData = nullptr;
    }
}
