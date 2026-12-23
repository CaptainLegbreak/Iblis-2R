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

struct ItemData_14026DF10
{
    char aUnk00[0xD0];
    void* pExtra;                   // 0xD0
};

struct Unit
{
    int type;
    unsigned char reserved[12];
    ItemData_14026DF10* data;       // 0x10
};

void sub_0000000140284D40(Unit*); // 0x140284D40

// Frees an item unit's data (and its extra block at +0xD0).
// 0x000000014026DF10
void sub_000000014026DF10(Unit* pUnit)
{
    if (pUnit && pUnit->type == 4)
    {
        sub_0000000140284D40(pUnit);
        if (pUnit->type == 4)
        {
            void* pExtra = pUnit->data->pExtra;
            if (pExtra)
            {
                sub_00000001407D0100();
                ((D2AllocatorStrc*)((char*)&allocator))->Free(pExtra);
                pUnit->data->pExtra = nullptr;
            }
        }
        ItemData_14026DF10* pData = pUnit->data;
        if (pData)
        {
            sub_00000001407D0100();
            ((D2AllocatorStrc*)((char*)&allocator))->Free(pData);
        }
    }
}
