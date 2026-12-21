// Takes a free slot from the chain of 16-slot blocks (under each block's lock), adding a new block at the front of
// the chain when every block is full, and returns a counted reference to it (null when no block can be made).
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedIncrement(long volatile* pValue);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Pool_140F469E0;
Pool_140F469E0* sub_0000000140F469E0(Pool_140F469E0* pThis);   // 0x0000000140F469E0

struct Slot_141082460
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x1A0 - 0x0C];
};

struct Block_141082460
{
    Block_141082460* pNext;                 // 0x00
    char tLock[0x28];                       // 0x08
    unsigned int nFree;                     // 0x30
    unsigned char aFree[256];               // 0x34
    Slot_141082460 aSlots[256];             // 0x138

    int Pop()
    {
        if (!nFree)
            return g_0000000141D38140;
        EnterCriticalSection((_RTL_CRITICAL_SECTION*)tLock);
        int nIndex = aFree[--nFree];
        LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tLock);
        return nIndex;
    }
};

struct SlotRef_141082460
{
    Slot_141082460* pSlot;

    SlotRef_141082460(Slot_141082460* p) : pSlot(p)
    {
        if (pSlot)
            _InterlockedIncrement(&pSlot->nRefs);
    }
};

struct Allocator_141082460
{
    SlotRef_141082460 Acquire(Block_141082460* pFirst);
};

// 0x0000000141082460
SlotRef_141082460 Allocator_141082460::Acquire(Block_141082460* pFirst)
{
    Block_141082460* pBlock = pFirst;
    do
    {
        int nIndex = pBlock->Pop();
        if (nIndex != g_0000000141D38140)
            return SlotRef_141082460(&pBlock->aSlots[nIndex]);
        pBlock = pBlock->pNext;
    } while (pBlock);
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Block_141082460), 0x80, 0) : sub_00000001407E2F70(sizeof(Block_141082460), 0x80, 0);
    pBlock = pMemory ? (Block_141082460*)sub_0000000140F469E0((Pool_140F469E0*)pMemory) : nullptr;
    if (pBlock)
    {
        pBlock->pNext = pFirst->pNext;
        pFirst->pNext = pBlock;
        int nIndex = pBlock->Pop();
        if (nIndex != g_0000000141D38140)
            return SlotRef_141082460(&pBlock->aSlots[nIndex]);
    }
    return SlotRef_141082460(nullptr);
}
