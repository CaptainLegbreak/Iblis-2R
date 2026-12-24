// 0x000000014002D200  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x000000014151F670.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_000000014002D200_ListNode
{
    sub_000000014002D200_ListNode* pNext;   // 0x00
    sub_000000014002D200_ListNode* pPrev;   // 0x08
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_000000014002D200_ListNode tFree;                         // 0x18
    sub_000000014002D200_ListNode tUsed;                         // 0x28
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
void sub_000000014151F670();   // 0x000000014151F670

extern sub_0000000140B4D810_Object g_0000000141D22820;   // 0x0000000141D22820

// 0x000000014002D200
int sub_000000014002D200()
{
    g_0000000141D22820.pAllocator = sub_0000000140B3AC60();
    g_0000000141D22820.nBlockSize = 0x1564;
    g_0000000141D22820.nChunkSize = 0x40;
    g_0000000141D22820.nAlign = 4;
    g_0000000141D22820.tFree.pNext = &g_0000000141D22820.tFree;
    g_0000000141D22820.tFree.pPrev = &g_0000000141D22820.tFree;
    g_0000000141D22820.tUsed.pNext = &g_0000000141D22820.tUsed;
    g_0000000141D22820.tUsed.pPrev = &g_0000000141D22820.tUsed;
    memset(g_0000000141D22820.aSlots, 0, sizeof(g_0000000141D22820.aSlots));
    g_0000000141D22820.pMemory = 0;
    g_0000000141D22820.nUnknown80 = 0;
    g_0000000141D22820.nCount = 0;
    g_0000000141D22820.nUnknown88 = 0;
    g_0000000141D22820.nUnknown90 = 0;
    g_0000000141D22820.nState = 1;
    InitializeSRWLock(&g_0000000141D22820.tLock);
    return atexit(sub_000000014151F670);
}
