// 0x000000014002D350  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x00000001415ADD60.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_000000014002D350_ListNode
{
    sub_000000014002D350_ListNode* pNext;   // 0x00
    sub_000000014002D350_ListNode* pPrev;   // 0x08
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_000000014002D350_ListNode tFree;                         // 0x18
    sub_000000014002D350_ListNode tUsed;                         // 0x28
    void* aSlots[8];                              // 0x38
    void* pMemory;                                // 0x78
    int nUnknown80;                               // 0x80
    int nCount;                                   // 0x84
    long long nUnknown88;                         // 0x88
    int nUnknown90;                               // 0x90
    int nState;                                   // 0x94
    _RTL_SRWLOCK tLock;                           // 0x98
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001415ADD60();   // 0x00000001415ADD60

extern sub_0000000140BC7BB0_Object g_0000000141E11A60;   // 0x0000000141E11A60

// 0x000000014002D350
int sub_000000014002D350()
{
    g_0000000141E11A60.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E11A60.nBlockSize = 0x1564;
    g_0000000141E11A60.nChunkSize = 0x40;
    g_0000000141E11A60.nAlign = 4;
    g_0000000141E11A60.tFree.pNext = &g_0000000141E11A60.tFree;
    g_0000000141E11A60.tFree.pPrev = &g_0000000141E11A60.tFree;
    g_0000000141E11A60.tUsed.pNext = &g_0000000141E11A60.tUsed;
    g_0000000141E11A60.tUsed.pPrev = &g_0000000141E11A60.tUsed;
    memset(g_0000000141E11A60.aSlots, 0, sizeof(g_0000000141E11A60.aSlots));
    g_0000000141E11A60.pMemory = 0;
    g_0000000141E11A60.nUnknown80 = 0;
    g_0000000141E11A60.nCount = 0;
    g_0000000141E11A60.nUnknown88 = 0;
    g_0000000141E11A60.nUnknown90 = 0;
    g_0000000141E11A60.nState = 1;
    InitializeSRWLock(&g_0000000141E11A60.tLock);
    return atexit(sub_00000001415ADD60);
}
