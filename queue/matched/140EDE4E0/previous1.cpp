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

struct Object_140EDE730;
Object_140EDE730* sub_0000000140EDE730(Object_140EDE730* pThis);   // 0x0000000140EDE730

struct Slot_140EDE4E0
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x80 - 0x5C];

    Slot_140EDE4E0()
    {
        sub_0000000140EDE730(reinterpret_cast<Object_140EDE730*>(this));
    }
};

struct Lock_140EDE4E0
{
    CRITICAL_SECTION tSection;

    Lock_140EDE4E0()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140EDE4E0
{
    void* pHead;                    // 0x00
    Lock_140EDE4E0 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[16];         // 0x34
    Slot_140EDE4E0 aSlots[16];            // 0x48

    Pool_140EDE4E0() : pHead(nullptr), nFree(16)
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
// 0x0000000140EDE4E0
Pool_140EDE4E0* sub_0000000140EDE4E0(Pool_140EDE4E0* pThis)
{
    return new (pThis) Pool_140EDE4E0();
}
