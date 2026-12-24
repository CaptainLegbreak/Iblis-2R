// 0x0000000140033C20  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x0000000141524780.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_0000000140033C20_ListNode
{
    sub_0000000140033C20_ListNode* pNext;   // 0x00
    sub_0000000140033C20_ListNode* pPrev;   // 0x08
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_0000000140033C20_ListNode tFree;                         // 0x18
    sub_0000000140033C20_ListNode tUsed;                         // 0x28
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
void sub_0000000141524780();   // 0x0000000141524780

extern sub_0000000140B4D810_Object g_0000000141D26040;   // 0x0000000141D26040

// 0x0000000140033C20
int sub_0000000140033C20()
{
    g_0000000141D26040.pAllocator = sub_0000000140B3AC60();
    g_0000000141D26040.nBlockSize = 0x50;
    g_0000000141D26040.nChunkSize = 0x200;
    g_0000000141D26040.nAlign = 8;
    g_0000000141D26040.tFree.pNext = &g_0000000141D26040.tFree;
    g_0000000141D26040.tFree.pPrev = &g_0000000141D26040.tFree;
    g_0000000141D26040.tUsed.pNext = &g_0000000141D26040.tUsed;
    g_0000000141D26040.tUsed.pPrev = &g_0000000141D26040.tUsed;
    memset(g_0000000141D26040.aSlots, 0, sizeof(g_0000000141D26040.aSlots));
    g_0000000141D26040.pMemory = 0;
    g_0000000141D26040.nUnknown80 = 0;
    g_0000000141D26040.nCount = 0;
    g_0000000141D26040.nUnknown88 = 0;
    g_0000000141D26040.nUnknown90 = 0;
    g_0000000141D26040.nState = 1;
    InitializeSRWLock(&g_0000000141D26040.tLock);
    return atexit(sub_0000000141524780);
}
