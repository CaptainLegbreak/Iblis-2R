struct Allocator_140982030
{
    void* p00;                                                          // 0x00
    void* p08;                                                          // 0x08
    void (*pfnFree)(Allocator_140982030* pAllocator, void* pMemory);    // 0x10
};

struct State_140982030
{
    unsigned char aData[0x28];
};

struct Target_140982030
{
    unsigned char aUnknown00[0x98];
    State_140982030 tState;                 // 0x98
};

struct Context_140982030
{
    Allocator_140982030* pAllocator;        // 0x000
    void* p08;                              // 0x008
    Target_140982030* pTarget;              // 0x010
    void* p18;                              // 0x018
    State_140982030* pState;                // 0x020
    unsigned char aUnknown28[0x730 - 0x28];
    void* pUserData;                        // 0x730
    void (*pfnRelease)(void* pUserData);    // 0x738
};

// Hands the saved state back to the target, then releases and frees the user data.
// 0x0000000140982030
void sub_0000000140982030(Context_140982030* pContext)
{
    Allocator_140982030* pAllocator = pContext->pAllocator;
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
