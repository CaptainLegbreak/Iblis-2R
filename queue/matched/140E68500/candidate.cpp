#include <new>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

typedef unsigned long long size_t;

struct Slot_140E68500
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x90 - 0x5C];

    Slot_140E68500();   // 0x0000000140E68620
};

struct Lock_140E68500
{
    CRITICAL_SECTION tSection;

    Lock_140E68500()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140E68500
{
    void* pHead;                    // 0x00
    Lock_140E68500 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[64];         // 0x34
    Slot_140E68500 aSlots[64];            // 0x78

    Pool_140E68500() : pHead(nullptr), nFree(64)
    {
        for (unsigned int i = 0; i < 64; ++i)
        {
            aFree[i] = (unsigned char)i;
            aSlots[i].pOwner = &nFree;
            aSlots[i].nIndex = i;
        }
    }
};

// Constructor: an empty head, a lock with a spin count of 32, and 64 free slots numbered in order.
// 0x0000000140E68500
Pool_140E68500* sub_0000000140E68500(Pool_140E68500* pThis)
{
    return new (pThis) Pool_140E68500();
}
