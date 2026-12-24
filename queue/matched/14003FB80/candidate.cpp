#include <string.h>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152C4A0();   // 0x000000014152C4A0


// Two empty lists point at themselves.
struct sub_000000014002D140_ListNode
{
    sub_000000014002D140_ListNode* pNext;
    sub_000000014002D140_ListNode* pPrev;
};

struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;                // 0x00
    int nBlockSize;                                 // 0x08
    int nChunkSize;                            // 0x0C
    int nAlign;                                 // 0x10
    char pad14[4];
    sub_000000014002D140_ListNode tFree;                  // 0x18
    sub_000000014002D140_ListNode tUsed;                 // 0x28
    void* aSlots[8];                                // 0x38
    void* pMemory;                                  // 0x78
    int nUnknown80;                                        // 0x80
    int nCount;                                     // 0x84
    long long nUnknown88;                                  // 0x88
    int nUnknown90;                                        // 0x90
    int nState;                                     // 0x94
};
extern sub_0000000140B4D810_Object g_0000000141D5BE90;   // 0x0000000141D5BE90

// The compiler's dynamic initializer (??__E) of the global pool at 0x141D5BE90: its allocator, sizes, two empty
// lists and cleared state, then registers its destructor with atexit.
// 0x000000014003FB80
int sub_000000014003FB80()
{
    g_0000000141D5BE90.pAllocator = sub_0000000140B3AC60();
    g_0000000141D5BE90.nBlockSize = 0xE60;
    g_0000000141D5BE90.tFree.pNext = &g_0000000141D5BE90.tFree;
    g_0000000141D5BE90.tFree.pPrev = &g_0000000141D5BE90.tFree;
    g_0000000141D5BE90.tUsed.pNext = &g_0000000141D5BE90.tUsed;
    g_0000000141D5BE90.tUsed.pPrev = &g_0000000141D5BE90.tUsed;
    g_0000000141D5BE90.pMemory = nullptr;
    g_0000000141D5BE90.nUnknown80 = 0;
    g_0000000141D5BE90.nCount = 0;
    g_0000000141D5BE90.nUnknown88 = 0;
    g_0000000141D5BE90.nUnknown90 = 0;
    g_0000000141D5BE90.nChunkSize = 0x200;
    g_0000000141D5BE90.nAlign = 8;
    memset(g_0000000141D5BE90.aSlots, 0, sizeof(g_0000000141D5BE90.aSlots));
    g_0000000141D5BE90.nState = 1;
    return atexit(sub_000000014152C4A0);
}
