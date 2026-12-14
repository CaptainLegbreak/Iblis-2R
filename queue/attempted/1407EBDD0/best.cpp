// Tears down the global lock-guarded state: frees its buffer, deletes its critical section, frees the state itself
// (each through the installed free hook, or the default free), then clears the global pointer and its count.
typedef void (*Free_00000001407F08C0)(void* pMemory, int nFlags);
extern Free_00000001407F08C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct State_1407EBDD0
{
    char pad00[0x08];
    CRITICAL_SECTION tLock;                 // 0x08
    void* pBuffer;                          // 0x30
};

extern State_1407EBDD0* g_0000000141DEA0C0;   // 0x0000000141DEA0C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8

// 0x00000001407EBDD0
void sub_00000001407EBDD0()
{
    State_1407EBDD0* pState = g_0000000141DEA0C0;
    if (pState)
    {
        if (pState->pBuffer)
        {
            FreeMemory(pState->pBuffer);
            pState->pBuffer = nullptr;
        }
        DeleteCriticalSection(&pState->tLock);
        FreeMemory(pState);
    }
    g_0000000141DEA0C0 = nullptr;
    g_0000000141DEA0C8 = 0;
}
