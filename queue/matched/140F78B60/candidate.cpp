// Under the global lock, frees the cached buffer through the installed free hook (or the default free) and clears its sizes.

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Guard_14093E9A0
{
    long volatile* pLock;
};

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);

struct SharedLock_14093E9A0;
extern SharedLock_14093E9A0 g_0000000141EBB628;   // 0x0000000141EBB628
extern void* g_0000000141EBB618;   // 0x0000000141EBB618
// iblis: differs read here as the cached buffer pointer (loaded as a qword, freed and cleared), not a char
extern int g_0000000141EBB620;   // 0x0000000141EBB620
extern int g_0000000141EBB624;   // 0x0000000141EBB624
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278

struct SharedLock_14093E9A0;
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The unused parameter keeps rcx's home slot taken, so the guard sits in rdx's home as in the original.
// 0x0000000140F78B60
void sub_0000000140F78B60(void* pUnused)
{
    Guard_14093E9A0 guard;
    sub_000000014093E9A0(&guard, &g_0000000141EBB628);
    void* pBuffer = g_0000000141EBB618;
    g_0000000141EBB620 = 0;
    if (pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBuffer, 0);
        else
            sub_00000001407E3030(pBuffer, 0);
        g_0000000141EBB618 = nullptr;
    }
    g_0000000141EBB624 = 0;
    _mm_mfence();
    _InterlockedExchange(guard.pLock, 0);
}
