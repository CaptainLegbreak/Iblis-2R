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

struct Slot_140E7AA70
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0xB8 - 0x5C];

    Slot_140E7AA70();   // 0x0000000140EC3DD0
};

struct Lock_140E7AA70
{
    CRITICAL_SECTION tSection;

    Lock_140E7AA70()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140E7AA70
{
    void* pHead;                    // 0x00
    Lock_140E7AA70 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[16];         // 0x34
    Slot_140E7AA70 aSlots[16];            // 0x48

    Pool_140E7AA70() : pHead(nullptr), nFree(16)
    {
        for (unsigned int i = 0; i < 16; ++i)
        {
            aFree[i] = (unsigned char)i;
            aSlots[i].pOwner = &nFree;
            aSlots[i].nIndex = i;
        }
    }
};

// Constructor: an empty head, a lock with a spin count of 32, and 16 free slots numbered in order.
// 0x0000000140E7AA70
Pool_140E7AA70* sub_0000000140E7AA70(Pool_140E7AA70* pThis)
{
    return new (pThis) Pool_140E7AA70();
}
