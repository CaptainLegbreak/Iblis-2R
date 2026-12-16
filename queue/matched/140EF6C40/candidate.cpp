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

struct Slot_140EF6C40
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0xA0 - 0x5C];

    Slot_140EF6C40();   // 0x0000000140EF75E0
};

struct Lock_140EF6C40
{
    CRITICAL_SECTION tSection;

    Lock_140EF6C40()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140EF6C40
{
    void* pHead;                    // 0x00
    Lock_140EF6C40 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[64];         // 0x34
    Slot_140EF6C40 aSlots[64];            // 0x78

    Pool_140EF6C40() : pHead(nullptr), nFree(64)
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
// 0x0000000140EF6C40
Pool_140EF6C40* sub_0000000140EF6C40(Pool_140EF6C40* pThis)
{
    return new (pThis) Pool_140EF6C40();
}
