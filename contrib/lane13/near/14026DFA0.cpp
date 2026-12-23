// iblis: std:c++17

struct D2ItemDataStrc
{
    char pad0[0x18];
    unsigned int dwItemFlags;
    char pad1[0xB4];
    void* pD0;
};

struct D2UnitStrc
{
    int dwUnitType;
    char pad0[0xC];
    D2ItemDataStrc* pItemData;
};

struct Allocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void Free(void* p);
};

extern char g_0000000141D0B100[];       // 0x0000000141D0B100
struct IAllocator_415AEB00;
typedef void* (*sub_000000014002CC70_AllocFn)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct IAllocator_415AEB00
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void* sub_0000000140BBD790(void* pMemory, unsigned long long nSize);   // 0x0000000140BBD790

extern IAllocator_415AEB00* g_0000000141D0B108;        // 0x0000000141D0B108
extern void* g_0000000141D0B110;                                  // 0x0000000141D0B110
extern unsigned long long g_0000000141D0B118;                     // 0x0000000141D0B118
extern void* g_0000000141D0B120;                                  // 0x0000000141D0B120

// An empty object whose constructor takes 50 MB (0x3200000) from the default allocator and sets a heap up in it.
struct HeapInit_1407D0100
{
    HeapInit_1407D0100()
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        g_0000000141D0B108 = pAllocator;
        sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        void* pMemory = pfnAlloc(pAllocator, 0x3200000, 0x10);
        g_0000000141D0B110 = pMemory;
        g_0000000141D0B118 = 0x3200000;
        g_0000000141D0B120 = sub_0000000140BBD790(pMemory, 0x3200000);
    }
};

namespace
{
// Sets the 50 MB heap up on first use (thread-safe static) and returns the static.
// 0x00000001407D0100
__declspec(noinline) HeapInit_1407D0100* sub_00000001407D0100_impl()
{
    static HeapInit_1407D0100 s_tHeap;
    return &s_tHeap;
}
}

inline HeapInit_1407D0100* sub_00000001407D0100() { return sub_00000001407D0100_impl(); }

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && 4 == pItem->dwUnitType && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

// 0x000000014026DFA0
void sub_000000014026DFA0(D2UnitStrc* pItem)
{
    if (pItem)
    {
        if (pItem->dwUnitType == 4 && pItem->pItemData) { 
            void* pMemory = pItem->pItemData->pD0;
            if (pMemory)
            {
                sub_00000001407D0100();
                reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(pMemory);
                pItem->pItemData->pD0 = nullptr;
            }
        
ITEMS_SetItemFlag(pItem, 0x20000000, 0);
ITEMS_SetItemFlag(pItem, 0x10000000, 0); } else { 
ITEMS_SetItemFlag(pItem, 0x20000000, 0);
ITEMS_SetItemFlag(pItem, 0x10000000, 0); }
    }
}
