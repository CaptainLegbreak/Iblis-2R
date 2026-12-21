// 0x0000000140030100  dynamic initializer of the block pool at 0x141E14800: the default allocator, block sizes, two
// empty lists and cleared slots; torn down at exit by 0x00000001415B0D00. (Same pool type as 0x0000000140033680,
// without the lock.)

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct IAllocator_415AEB00;

struct sub_0000000140033680_ListNode
{
    sub_0000000140033680_ListNode* pNext;   // 0x00
    sub_0000000140033680_ListNode* pPrev;   // 0x08
};

struct Pool_15B2CC0
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_0000000140033680_ListNode tFree;          // 0x18
    sub_0000000140033680_ListNode tUsed;          // 0x28
    void* aSlots[8];                              // 0x38
    void* pMemory;                                // 0x78
    int nUnknown80;                               // 0x80
    int nCount;                                   // 0x84
    long long nUnknown88;                         // 0x88
    int nUnknown90;                               // 0x90
    int nState;                                   // 0x94
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001415B0D00();   // 0x00000001415B0D00

extern Pool_15B2CC0 g_0000000141E14800;   // 0x0000000141E14800
// iblis: differs the pool object itself, laid out as a struct here (as in 0x00000001415B0D00)

// 0x0000000140030100
int sub_0000000140030100()
{
    g_0000000141E14800.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E14800.nBlockSize = 0x10;
    g_0000000141E14800.nChunkSize = 0xFA;
    g_0000000141E14800.nAlign = 8;
    g_0000000141E14800.tFree.pNext = &g_0000000141E14800.tFree;
    g_0000000141E14800.tFree.pPrev = &g_0000000141E14800.tFree;
    g_0000000141E14800.tUsed.pNext = &g_0000000141E14800.tUsed;
    g_0000000141E14800.tUsed.pPrev = &g_0000000141E14800.tUsed;
    memset(g_0000000141E14800.aSlots, 0, sizeof(g_0000000141E14800.aSlots));
    g_0000000141E14800.pMemory = 0;
    g_0000000141E14800.nUnknown80 = 0;
    g_0000000141E14800.nCount = 0;
    g_0000000141E14800.nUnknown88 = 0;
    g_0000000141E14800.nUnknown90 = 0;
    g_0000000141E14800.nState = 1;
    return atexit(sub_00000001415B0D00);
}
