// 0x000000014152C700: exit-time destructor of a global pooled array of 0x110-byte elements:
// destroys the elements, then returns the storage to the registry at 0x141C1C410 under its lock.

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1405DB530;

void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0

extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

struct Element_14152C700
{
    char aData[0x110];
};

void sub_00000001407E1F40(Element_14152C700* pFirst, Element_14152C700* pLast);   // 0x00000001407E1F40
// iblis: differs the array here steps by 0x110 bytes per element, larger than the tree's Element_00000001407E1F40, so the range is typed with a 0x110-byte element

extern Element_14152C700* g_0000000141D5CBE8;   // 0x0000000141D5CBE8
extern unsigned long long g_0000000141D5CBF0;   // 0x0000000141D5CBF0
extern unsigned long long g_0000000141D5CBF8;   // 0x0000000141D5CBF8

// 0x000000014152C700
void sub_000000014152C700()
{
    sub_00000001407E1F40(g_0000000141D5CBE8, g_0000000141D5CBE8 + g_0000000141D5CBF0);
    if (!(g_0000000141D5CBF8 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D5CBE8;
        AcquireSRWLockExclusive(&g_0000000141C1C418);
        sub_0000000140B437E0(g_0000000141C1C410, pMemory);
        ReleaseSRWLockExclusive(&g_0000000141C1C418);
        g_0000000141D5CBE8 = nullptr;
    }
}
