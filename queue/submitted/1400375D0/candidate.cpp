// 0x00000001400375D0  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x00000001415B5890.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_00000001400375D0_ListNode
{
    sub_00000001400375D0_ListNode* pNext;   // 0x00
    sub_00000001400375D0_ListNode* pPrev;   // 0x08
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_00000001400375D0_ListNode tFree;                         // 0x18
    sub_00000001400375D0_ListNode tUsed;                         // 0x28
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
void sub_00000001415B5890();   // 0x00000001415B5890

extern sub_0000000140BC7BB0_Object g_0000000141E26B20;   // 0x0000000141E26B20

// 0x00000001400375D0
int sub_00000001400375D0()
{
    g_0000000141E26B20.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E26B20.nBlockSize = 0x70;
    g_0000000141E26B20.nChunkSize = 0x40;
    g_0000000141E26B20.nAlign = 8;
    g_0000000141E26B20.tFree.pNext = &g_0000000141E26B20.tFree;
    g_0000000141E26B20.tFree.pPrev = &g_0000000141E26B20.tFree;
    g_0000000141E26B20.tUsed.pNext = &g_0000000141E26B20.tUsed;
    g_0000000141E26B20.tUsed.pPrev = &g_0000000141E26B20.tUsed;
    memset(g_0000000141E26B20.aSlots, 0, sizeof(g_0000000141E26B20.aSlots));
    g_0000000141E26B20.pMemory = 0;
    g_0000000141E26B20.nUnknown80 = 0;
    g_0000000141E26B20.nCount = 0;
    g_0000000141E26B20.nUnknown88 = 0;
    g_0000000141E26B20.nUnknown90 = 0;
    g_0000000141E26B20.nState = 1;
    InitializeSRWLock(&g_0000000141E26B20.tLock);
    return atexit(sub_00000001415B5890);
}
