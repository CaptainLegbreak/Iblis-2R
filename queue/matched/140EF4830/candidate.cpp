// Under the global lock, frees the cached buffer through the installed free hook (or the default free) and clears its sizes.

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Guard_1408CD130
{
    long volatile* pLock;
};

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);

struct SharedLock_1408CD130;
extern SharedLock_1408CD130 g_0000000141DCC188;   // 0x0000000141DCC188
extern void* g_0000000141DCC178;   // 0x0000000141DCC178
// iblis: differs read here as the cached buffer pointer (loaded as a qword, freed and cleared), not a char
extern int g_0000000141DCC180;   // 0x0000000141DCC180
extern int g_0000000141DCC184;   // 0x0000000141DCC184
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068

struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The unused parameter keeps rcx's home slot taken, so the guard sits in rdx's home as in the original.
// 0x0000000140EF4830
void sub_0000000140EF4830(void* pUnused)
{
    Guard_1408CD130 guard;
    sub_00000001408CD130(&guard, &g_0000000141DCC188);
    void* pBuffer = g_0000000141DCC178;
    g_0000000141DCC180 = 0;
    if (pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBuffer, 0);
        else
            sub_0000000140771F10(pBuffer, 0);
        g_0000000141DCC178 = nullptr;
    }
    g_0000000141DCC184 = 0;
    _mm_mfence();
    _InterlockedExchange(guard.pLock, 0);
}
