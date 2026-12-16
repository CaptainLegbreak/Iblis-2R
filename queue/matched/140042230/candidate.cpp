// 0x0000000140042230  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x00000001415BC5F0.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_0000000140042230_ListNode
{
    sub_0000000140042230_ListNode* pNext;   // 0x00
    sub_0000000140042230_ListNode* pPrev;   // 0x08
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_0000000140042230_ListNode tFree;                         // 0x18
    sub_0000000140042230_ListNode tUsed;                         // 0x28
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
void sub_00000001415BC5F0();   // 0x00000001415BC5F0

extern sub_0000000140BC7BB0_Object g_0000000141E4F730;   // 0x0000000141E4F730

// 0x0000000140042230
int sub_0000000140042230()
{
    g_0000000141E4F730.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E4F730.nBlockSize = 0x200;
    g_0000000141E4F730.nChunkSize = 0x400;
    g_0000000141E4F730.nAlign = 0x10;
    g_0000000141E4F730.tFree.pNext = &g_0000000141E4F730.tFree;
    g_0000000141E4F730.tFree.pPrev = &g_0000000141E4F730.tFree;
    g_0000000141E4F730.tUsed.pNext = &g_0000000141E4F730.tUsed;
    g_0000000141E4F730.tUsed.pPrev = &g_0000000141E4F730.tUsed;
    memset(g_0000000141E4F730.aSlots, 0, sizeof(g_0000000141E4F730.aSlots));
    g_0000000141E4F730.pMemory = 0;
    g_0000000141E4F730.nUnknown80 = 0;
    g_0000000141E4F730.nCount = 0;
    g_0000000141E4F730.nUnknown88 = 0;
    g_0000000141E4F730.nUnknown90 = 0;
    g_0000000141E4F730.nState = 1;
    InitializeSRWLock(&g_0000000141E4F730.tLock);
    return atexit(sub_00000001415BC5F0);
}
