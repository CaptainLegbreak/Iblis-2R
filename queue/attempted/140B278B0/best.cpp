// iblis: eh:sc
struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern _RTL_SRWLOCK_STUB g_0000000141E53888;   // 0x0000000141E53888
extern unsigned int g_0000000141F262C4;          // 0x0000000141F262C4  size of the shared scratch buffer
extern unsigned long long g_0000000141F26498;    // 0x0000000141F26498  thread that holds it (0 = free)
extern void* g_0000000141F264A0;                 // 0x0000000141F264A0  the shared scratch buffer

struct LockGuard_140B278B0
{
    _RTL_SRWLOCK_STUB* pLock;

    explicit LockGuard_140B278B0(_RTL_SRWLOCK_STUB* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B278B0() { ReleaseSRWLockExclusive(pLock); }
};

// Hands out a scratch buffer of at least nSize bytes: the shared one (grown when too small, and marked as held by
// this thread) when no thread holds it, otherwise a fresh allocation; says which through pbShared.
// 0x0000000140B278B0
void* sub_0000000140B278B0(unsigned int nSize, int* pbShared)
{
    LockGuard_140B278B0 tGuard(&g_0000000141E53888);
    unsigned long nThread = GetCurrentThreadId();
    int bShared = 0;
    void* pBuffer = g_0000000141F264A0;
    if (!pBuffer)
    {
        g_0000000141F262C4 = nSize;
        pBuffer = sub_0000000140BB4BD0()->Allocate(nSize, 16);
        g_0000000141F264A0 = pBuffer;
        g_0000000141F26498 = bShared;
    }
    if (pBuffer && g_0000000141F26498)
        pBuffer = sub_0000000140BB4BD0()->Allocate(nSize, 16);
    else
    {
        if (g_0000000141F262C4 < nSize)
        {
            sub_0000000140BB4BD0()->Free(g_0000000141F264A0);
            g_0000000141F262C4 = nSize;
            pBuffer = sub_0000000140BB4BD0()->Allocate(nSize, 16);
            g_0000000141F264A0 = pBuffer;
        }
        g_0000000141F26498 = nThread;
        bShared = 1;
    }
    *pbShared = bShared;
    return pBuffer;
}
