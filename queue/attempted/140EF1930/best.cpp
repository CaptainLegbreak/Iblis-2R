// Hands out a free slot from a chain of 4-slot pools: takes the first free slot of the first pool that has one
// (under that pool's lock), or else allocates a new pool (0x218 bytes, 128-aligned), links it after the first and
// takes from it. Returns a counted reference to the slot, or an empty one when nothing could be had.
#include <new>
#include <intrin.h>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

extern int g_0000000141D38140;   // 0x0000000141D38140: no free slot

struct Slot_140EF1930
{
    char pad00[0x08];
    volatile long nRefs;            // 0x08
    char pad0C[0x78 - 0x0C];
};

struct Pool_140EF1930
{
    Pool_140EF1930* pNext;          // 0x00
    CRITICAL_SECTION tLock;         // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[4];         // 0x34
    Slot_140EF1930 aSlots[4];       // 0x38

    unsigned int Pop()
    {
        if (!nFree)
            return g_0000000141D38140;
        EnterCriticalSection(&tLock);
        unsigned int nIndex = aFree[--nFree];
        LeaveCriticalSection(&tLock);
        return nIndex;
    }
};

Pool_140EF1930* sub_0000000140EF1A30(Pool_140EF1930* pThis);   // 0x0000000140EF1A30

struct SlotRef_140EF1930
{
    Slot_140EF1930* pSlot;

    SlotRef_140EF1930() : pSlot(nullptr) {}
    explicit SlotRef_140EF1930(Slot_140EF1930* p) : pSlot(p)
    {
        if (pSlot)
            _InterlockedIncrement(&pSlot->nRefs);
    }
};

struct Manager_140EF1930
{
    SlotRef_140EF1930 Acquire(Pool_140EF1930* pFirst);
};

// 0x0000000140EF1930
SlotRef_140EF1930 Manager_140EF1930::Acquire(Pool_140EF1930* pFirst)
{
    Pool_140EF1930* pPool = pFirst;
    unsigned int nIndex;
    for (;;)
    {
        nIndex = pPool->Pop();
        if (nIndex != (unsigned int)g_0000000141D38140)
            break;
        pPool = pPool->pNext;
        if (!pPool)
        {
            void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x218, 0x80, 0) : sub_00000001407E2F70(0x218, 0x80, 0);
            if (!pMemory)
                return SlotRef_140EF1930();
            pPool = sub_0000000140EF1A30((Pool_140EF1930*)pMemory);
            if (!pPool)
                return SlotRef_140EF1930();
            pPool->pNext = pFirst->pNext;
            pFirst->pNext = pPool;
            nIndex = pPool->Pop();
            if (nIndex == (unsigned int)g_0000000141D38140)
                return SlotRef_140EF1930();
            break;
        }
    }
    return SlotRef_140EF1930(&pPool->aSlots[nIndex]);
}
