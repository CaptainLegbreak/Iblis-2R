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
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Slot_140F469E0
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x1A0 - 0x5C];

    Slot_140F469E0();   // 0x0000000140FB35E0
};

struct Lock_140F469E0
{
    CRITICAL_SECTION tSection;

    Lock_140F469E0()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140F469E0
{
    void* pHead;                    // 0x00
    Lock_140F469E0 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[256];         // 0x34
    Slot_140F469E0 aSlots[256];            // 0x138

    Pool_140F469E0() : pHead(nullptr), nFree(256)
    {
        for (unsigned int i = 0; i < 256; ++i)
        {
            aFree[i] = (unsigned char)i;
            aSlots[i].pOwner = &nFree;
            aSlots[i].nIndex = i;
        }
    }
};

// Constructor: an empty head, a lock with a spin count of 32, and 256 free slots numbered in order.
// 0x0000000140F469E0
Pool_140F469E0* sub_0000000140F469E0(Pool_140F469E0* pThis)
{
    return new (pThis) Pool_140F469E0();
}
