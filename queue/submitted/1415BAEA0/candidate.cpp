// 0x00000001415BAEA0: exit-time destructor of a global pooled array of 0x110-byte elements:
// destroys the elements, then returns the storage to the registry at 0x141D0B5E0 under its lock.

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

struct Element_1415BAEA0
{
    char aData[0x110];
};

void sub_00000001408530F0(Element_1415BAEA0* pFirst, Element_1415BAEA0* pLast);   // 0x00000001408530F0
// iblis: differs the array here steps by 0x110 bytes per element, larger than the tree's Element_00000001408530F0, so the range is typed with a 0x110-byte element

extern Element_1415BAEA0* g_0000000141E4BE98;   // 0x0000000141E4BE98
extern unsigned long long g_0000000141E4BEA0;   // 0x0000000141E4BEA0
extern unsigned long long g_0000000141E4BEA8;   // 0x0000000141E4BEA8

// 0x00000001415BAEA0
void sub_00000001415BAEA0()
{
    sub_00000001408530F0(g_0000000141E4BE98, g_0000000141E4BE98 + g_0000000141E4BEA0);
    if (!(g_0000000141E4BEA8 & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141E4BE98;
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
        sub_0000000140BBDAF0(g_0000000141D0B5E0, pMemory);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
        g_0000000141E4BE98 = nullptr;
    }
}
