// 0x00000001400408A0  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x000000014152CFC0.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_00000001400408A0_ListNode
{
    sub_00000001400408A0_ListNode* pNext;   // 0x00
    sub_00000001400408A0_ListNode* pPrev;   // 0x08
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_00000001400408A0_ListNode tFree;                         // 0x18
    sub_00000001400408A0_ListNode tUsed;                         // 0x28
    void* aSlots[8];                              // 0x38
    void* pMemory;                                // 0x78
    int nUnknown80;                               // 0x80
    int nCount;                                   // 0x84
    long long nUnknown88;                         // 0x88
    int nUnknown90;                               // 0x90
    int nState;                                   // 0x94
    _RTL_SRWLOCK tLock;                           // 0x98
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014152CFC0();   // 0x000000014152CFC0

extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900

// 0x00000001400408A0
int sub_00000001400408A0()
{
    g_0000000141D5F900.pAllocator = sub_0000000140B3AC60();
    g_0000000141D5F900.nBlockSize = 0x4690;
    g_0000000141D5F900.nChunkSize = 0x10;
    g_0000000141D5F900.nAlign = 0x10;
    g_0000000141D5F900.tFree.pNext = &g_0000000141D5F900.tFree;
    g_0000000141D5F900.tFree.pPrev = &g_0000000141D5F900.tFree;
    g_0000000141D5F900.tUsed.pNext = &g_0000000141D5F900.tUsed;
    g_0000000141D5F900.tUsed.pPrev = &g_0000000141D5F900.tUsed;
    memset(g_0000000141D5F900.aSlots, 0, sizeof(g_0000000141D5F900.aSlots));
    g_0000000141D5F900.pMemory = 0;
    g_0000000141D5F900.nUnknown80 = 0;
    g_0000000141D5F900.nCount = 0;
    g_0000000141D5F900.nUnknown88 = 0;
    g_0000000141D5F900.nUnknown90 = 0;
    g_0000000141D5F900.nState = 1;
    InitializeSRWLock(&g_0000000141D5F900.tLock);
    return atexit(sub_000000014152CFC0);
}
