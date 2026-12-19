// 0x00000001400416E0  dynamic initializer of a global block pool: the default allocator, block sizes, two empty lists,
// cleared slots and a lock; torn down at exit by 0x00000001415BBF80.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;

struct sub_00000001400416E0_ListNode
{
    sub_00000001400416E0_ListNode* pNext;   // 0x00
    sub_00000001400416E0_ListNode* pPrev;   // 0x08
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_00000001400416E0_ListNode tFree;                         // 0x18
    sub_00000001400416E0_ListNode tUsed;                         // 0x28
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
void sub_00000001415BBF80();   // 0x00000001415BBF80

extern sub_0000000140BC7BB0_Object g_0000000141E4EED0;   // 0x0000000141E4EED0

// 0x00000001400416E0
int sub_00000001400416E0()
{
    g_0000000141E4EED0.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E4EED0.nBlockSize = 0x18;
    g_0000000141E4EED0.nChunkSize = 0x800;
    g_0000000141E4EED0.nAlign = 8;
    g_0000000141E4EED0.tFree.pNext = &g_0000000141E4EED0.tFree;
    g_0000000141E4EED0.tFree.pPrev = &g_0000000141E4EED0.tFree;
    g_0000000141E4EED0.tUsed.pNext = &g_0000000141E4EED0.tUsed;
    g_0000000141E4EED0.tUsed.pPrev = &g_0000000141E4EED0.tUsed;
    memset(g_0000000141E4EED0.aSlots, 0, sizeof(g_0000000141E4EED0.aSlots));
    g_0000000141E4EED0.pMemory = 0;
    g_0000000141E4EED0.nUnknown80 = 0;
    g_0000000141E4EED0.nCount = 0;
    g_0000000141E4EED0.nUnknown88 = 0;
    g_0000000141E4EED0.nUnknown90 = 0;
    g_0000000141E4EED0.nState = 2;
    InitializeSRWLock(&g_0000000141E4EED0.tLock);
    return atexit(sub_00000001415BBF80);
}
