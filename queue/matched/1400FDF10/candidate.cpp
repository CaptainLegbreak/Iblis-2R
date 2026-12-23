struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Allocator_1400FDF10
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

#pragma pack(push, 1)
struct UnitRef_1400FDF10
{
    unsigned char n00;
    unsigned char nUnitType;                       // 0x01
    unsigned int nUnitId;                          // 0x02
};
#pragma pack(pop)

struct UnitView_1400FDF10
{
    char pad000[0xF8];
    void* pAttachment;                             // 0xF8
};

// Finds the unit and frees its attachment through the global allocator, clearing the slot.
// 0x00000001400FDF10
void sub_00000001400FDF10(const UnitRef_1400FDF10& tRef)
{
    UnitRef_1400FDF10 tCopy = tRef;
    UnitView_1400FDF10* pUnit = reinterpret_cast<UnitView_1400FDF10*>(sub_000000014006DD30(tCopy.nUnitId, tCopy.nUnitType));
    if (pUnit)
    {
        void* pAttachment = pUnit->pAttachment;
        if (pAttachment)
        {
            sub_00000001407D0100();
            reinterpret_cast<Allocator_1400FDF10*>((char*)&allocator)->Free(pAttachment);
        }
        pUnit->pAttachment = 0;
    }
}
