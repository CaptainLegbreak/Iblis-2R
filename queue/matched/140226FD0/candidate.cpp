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

struct ItemData_140226FD0
{
    char aUnk00[0xD0];
    void* pExtra;                   // 0xD0
};

struct Unit
{
    int type;
    unsigned char reserved[12];
    ItemData_140226FD0* data;       // 0x10
};

void sub_000000014023DD50(Unit*); // 0x14023DD50

// Frees an item unit's data (and its extra block at +0xD0).
// 0x0000000140226FD0
void sub_0000000140226FD0(Unit* pUnit)
{
    if (pUnit && pUnit->type == 4)
    {
        sub_000000014023DD50(pUnit);
        if (pUnit->type == 4)
        {
            void* pExtra = pUnit->data->pExtra;
            if (pExtra)
            {
                sub_000000014075F1C0();
                ((D2AllocatorStrc*)((char*)&allocator))->Free(pExtra);
                pUnit->data->pExtra = nullptr;
            }
        }
        ItemData_140226FD0* pData = pUnit->data;
        if (pData)
        {
            sub_000000014075F1C0();
            ((D2AllocatorStrc*)((char*)&allocator))->Free(pData);
        }
    }
}
