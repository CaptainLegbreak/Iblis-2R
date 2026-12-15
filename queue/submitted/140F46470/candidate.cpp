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

struct Object_0000000140FBD990;
Object_0000000140FBD990* sub_0000000140FBD990(Object_0000000140FBD990* pThis);   // 0x0000000140FBD990

struct Slot_140F46470
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x70 - 0x5C];

    Slot_140F46470()
    {
        sub_0000000140FBD990(reinterpret_cast<Object_0000000140FBD990*>(this));
    }
};

struct Lock_140F46470
{
    CRITICAL_SECTION tSection;

    Lock_140F46470()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140F46470
{
    void* pHead;                    // 0x00
    Lock_140F46470 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[128];         // 0x34
    Slot_140F46470 aSlots[128];            // 0xB8

    Pool_140F46470() : pHead(nullptr), nFree(128)
    {
        for (unsigned int i = 0; i < 128; ++i)
        {
            aFree[i] = (unsigned char)i;
            aSlots[i].pOwner = &nFree;
            aSlots[i].nIndex = i;
        }
    }
};

// Constructor: an empty head, a lock with a spin count of 32, and 128 free slots numbered in order.
// 0x0000000140F46470
Pool_140F46470* sub_0000000140F46470(Pool_140F46470* pThis)
{
    return new (pThis) Pool_140F46470();
}
