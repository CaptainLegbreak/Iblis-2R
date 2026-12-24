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

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct ItemExtra_140226E40
{
    unsigned int nValue00;                  // 0x00
    unsigned short nValue04;                // 0x04
    unsigned long long aSlots[8];           // 0x08
};

struct ItemData_140226E40
{
    char aUnk00[0xD0];
    ItemExtra_140226E40* pExtra;            // 0xD0
};

struct Unit_140226E40
{
    int type;
    unsigned char reserved[12];
    ItemData_140226E40* data;               // 0x10
};

static __forceinline int IsItem(Unit_140226E40* u) { return (u ? u->type : 6) == 4; }
static __forceinline ItemExtra_140226E40* GetExtra_140226E40(Unit_140226E40* pUnit)
{
    if (IsItem(pUnit))
        return pUnit->data->pExtra;
    return nullptr;
}

static __forceinline void SetSlot_140226E40(Unit_140226E40* pUnit, int nSlot, unsigned long long nValue)
{
    ItemExtra_140226E40* pExtra = GetExtra_140226E40(pUnit);
    if (pExtra)
        pExtra->aSlots[nSlot] = nValue;
}


// 0x0000000140226E40
void sub_0000000140226E40(Unit_140226E40* pUnit)
{
    if (pUnit && pUnit->type == 4)
    {
        sub_000000014075F1C0();
        void* pMemory = ((D2AllocatorStrc*)((char*)&allocator))->Alloc(sizeof(ItemExtra_140226E40), 0x10);
        pUnit->data->pExtra = new (pMemory) ItemExtra_140226E40();
        for (int n = 0; n < 8; ++n) SetSlot_140226E40(pUnit, n, 0xFFFFFFFF);
        if (auto* p = GetExtra_140226E40(pUnit)) p->nValue04 = 0;
        if (auto* p = GetExtra_140226E40(pUnit)) p->nValue00 = 0;
    }
}
