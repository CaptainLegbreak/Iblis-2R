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

struct Object_0000000140F396C0;
Object_0000000140F396C0* sub_0000000140F396C0(Object_0000000140F396C0* pThis);   // 0x0000000140F396C0

struct Slot_140EC2140
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x70 - 0x5C];

    Slot_140EC2140()
    {
        sub_0000000140F396C0(reinterpret_cast<Object_0000000140F396C0*>(this));
    }
};

struct Lock_140EC2140
{
    CRITICAL_SECTION tSection;

    Lock_140EC2140()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140EC2140
{
    void* pHead;                    // 0x00
    Lock_140EC2140 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[128];         // 0x34
    Slot_140EC2140 aSlots[128];            // 0xB8

    Pool_140EC2140() : pHead(nullptr), nFree(128)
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
// 0x0000000140EC2140
Pool_140EC2140* sub_0000000140EC2140(Pool_140EC2140* pThis)
{
    return new (pThis) Pool_140EC2140();
}
