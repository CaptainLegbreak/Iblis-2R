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

struct Pool_140EDE4E0;
Pool_140EDE4E0* sub_0000000140EDE4E0(Pool_140EDE4E0* pThis);   // 0x0000000140EDE4E0

struct Slot_140EDE3D0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x80 - 0x0C];
};

struct Block_140EDE3D0
{
    Block_140EDE3D0* pNext;                 // 0x00
    char tLock[0x28];                       // 0x08
    unsigned int nFree;                     // 0x30
    unsigned char aFree[16];                // 0x34
    Slot_140EDE3D0 aSlots[16];              // 0x48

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

struct SlotRef_140EDE3D0
{
    Slot_140EDE3D0* pSlot;

    SlotRef_140EDE3D0(Slot_140EDE3D0* p) : pSlot(p)
    {
        if (pSlot)
            _InterlockedIncrement(&pSlot->nRefs);
    }
};

struct Allocator_140EDE3D0
{
    SlotRef_140EDE3D0 Acquire(Block_140EDE3D0* pFirst);
};

// 0x0000000140EDE3D0
SlotRef_140EDE3D0 Allocator_140EDE3D0::Acquire(Block_140EDE3D0* pFirst)
{
    Block_140EDE3D0* pBlock = pFirst;
    int nIndex;
    do
    {
        nIndex = pBlock->Pop();
        if (nIndex != g_0000000141D38140)
            return SlotRef_140EDE3D0(&pBlock->aSlots[nIndex]);
        pBlock = pBlock->pNext;
    } while (pBlock);
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Block_140EDE3D0), 0x80, 0) : sub_00000001407E2F70(sizeof(Block_140EDE3D0), 0x80, 0);
    pBlock = pMemory ? (Block_140EDE3D0*)sub_0000000140EDE4E0((Pool_140EDE4E0*)pMemory) : nullptr;
    if (pBlock)
    {
        pBlock->pNext = pFirst->pNext;
        pFirst->pNext = pBlock;
        nIndex = pBlock->Pop();
        if (nIndex != g_0000000141D38140)
            return SlotRef_140EDE3D0(&pBlock->aSlots[nIndex]);
    }
    return SlotRef_140EDE3D0(nullptr);
}
