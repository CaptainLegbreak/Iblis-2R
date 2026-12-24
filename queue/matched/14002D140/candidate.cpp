// 0x000000014002D140  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x000000014151F620.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_000000014002D140_ListNode
{
    sub_000000014002D140_ListNode* pNext;   // 0x00
    sub_000000014002D140_ListNode* pPrev;   // 0x08
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_000000014002D140_ListNode tFree;                         // 0x18
    sub_000000014002D140_ListNode tUsed;                         // 0x28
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
void sub_000000014151F620();   // 0x000000014151F620

extern sub_0000000140B4D810_Object g_0000000141D22780;   // 0x0000000141D22780

// 0x000000014002D140
int sub_000000014002D140()
{
    g_0000000141D22780.pAllocator = sub_0000000140B3AC60();
    g_0000000141D22780.nBlockSize = 0x40;
    g_0000000141D22780.nChunkSize = 0x40;
    g_0000000141D22780.nAlign = 8;
    g_0000000141D22780.tFree.pNext = &g_0000000141D22780.tFree;
    g_0000000141D22780.tFree.pPrev = &g_0000000141D22780.tFree;
    g_0000000141D22780.tUsed.pNext = &g_0000000141D22780.tUsed;
    g_0000000141D22780.tUsed.pPrev = &g_0000000141D22780.tUsed;
    memset(g_0000000141D22780.aSlots, 0, sizeof(g_0000000141D22780.aSlots));
    g_0000000141D22780.pMemory = 0;
    g_0000000141D22780.nUnknown80 = 0;
    g_0000000141D22780.nCount = 0;
    g_0000000141D22780.nUnknown88 = 0;
    g_0000000141D22780.nUnknown90 = 0;
    g_0000000141D22780.nState = 1;
    InitializeSRWLock(&g_0000000141D22780.tLock);
    return atexit(sub_000000014151F620);
}
