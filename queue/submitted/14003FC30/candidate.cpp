#include <string.h>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BAC40();   // 0x00000001415BAC40


// Two empty lists point at themselves.
struct sub_000000014002D290_ListNode
{
    sub_000000014002D290_ListNode* pNext;
    sub_000000014002D290_ListNode* pPrev;
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;                // 0x00
    int nBlockSize;                                 // 0x08
    int nChunkSize;                            // 0x0C
    int nAlign;                                 // 0x10
    char pad14[4];
    sub_000000014002D290_ListNode tFree;                  // 0x18
    sub_000000014002D290_ListNode tUsed;                 // 0x28
    void* aSlots[8];                                // 0x38
    void* pMemory;                                  // 0x78
    int nUnknown80;                                        // 0x80
    int nCount;                                     // 0x84
    long long nUnknown88;                                  // 0x88
    int nUnknown90;                                        // 0x90
    int nState;                                     // 0x94
};
extern sub_0000000140BC7BB0_Object g_0000000141E4B140;   // 0x0000000141E4B140

// The compiler's dynamic initializer (??__E) of the global pool at 0x141E4B140: its allocator, sizes, two empty
// lists and cleared state, then registers its destructor with atexit.
// 0x000000014003FC30
int sub_000000014003FC30()
{
    g_0000000141E4B140.pAllocator = sub_0000000140BB4BD0();
    g_0000000141E4B140.nBlockSize = 0xE60;
    g_0000000141E4B140.tFree.pNext = &g_0000000141E4B140.tFree;
    g_0000000141E4B140.tFree.pPrev = &g_0000000141E4B140.tFree;
    g_0000000141E4B140.tUsed.pNext = &g_0000000141E4B140.tUsed;
    g_0000000141E4B140.tUsed.pPrev = &g_0000000141E4B140.tUsed;
    g_0000000141E4B140.pMemory = nullptr;
    g_0000000141E4B140.nUnknown80 = 0;
    g_0000000141E4B140.nCount = 0;
    g_0000000141E4B140.nUnknown88 = 0;
    g_0000000141E4B140.nUnknown90 = 0;
    g_0000000141E4B140.nChunkSize = 0x200;
    g_0000000141E4B140.nAlign = 8;
    memset(g_0000000141E4B140.aSlots, 0, sizeof(g_0000000141E4B140.aSlots));
    g_0000000141E4B140.nState = 1;
    return atexit(sub_00000001415BAC40);
}
