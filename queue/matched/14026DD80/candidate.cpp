// Gives an item unit (type 4) a fresh, zeroed extra block at +0xD0 of its data, then sets the block's eight slots to
// 0xFFFFFFFF and its leading word and dword to 0.
#include <new>

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct ItemExtra_14026DD80
{
    unsigned int nValue00;                  // 0x00
    unsigned short nValue04;                // 0x04
    unsigned long long aSlots[8];           // 0x08
};

struct ItemData_14026DD80
{
    char aUnk00[0xD0];
    ItemExtra_14026DD80* pExtra;            // 0xD0
};

struct Unit_14026DD80
{
    int type;
    unsigned char reserved[12];
    ItemData_14026DD80* data;               // 0x10
};

static __forceinline int IsItem(Unit_14026DD80* u) { return (u ? u->type : 6) == 4; }
static __forceinline ItemExtra_14026DD80* GetExtra_14026DD80(Unit_14026DD80* pUnit)
{
    if (IsItem(pUnit))
        return pUnit->data->pExtra;
    return nullptr;
}

static __forceinline void SetSlot_14026DD80(Unit_14026DD80* pUnit, int nSlot, unsigned long long nValue)
{
    ItemExtra_14026DD80* pExtra = GetExtra_14026DD80(pUnit);
    if (pExtra)
        pExtra->aSlots[nSlot] = nValue;
}


// 0x000000014026DD80
void sub_000000014026DD80(Unit_14026DD80* pUnit)
{
    if (pUnit && pUnit->type == 4)
    {
        sub_00000001407D0100();
        void* pMemory = ((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(ItemExtra_14026DD80), 0x10);
        pUnit->data->pExtra = new (pMemory) ItemExtra_14026DD80();
        for (int n = 0; n < 8; ++n) SetSlot_14026DD80(pUnit, n, 0xFFFFFFFF);
        if (auto* p = GetExtra_14026DD80(pUnit)) p->nValue04 = 0;
        if (auto* p = GetExtra_14026DD80(pUnit)) p->nValue00 = 0;
    }
}
