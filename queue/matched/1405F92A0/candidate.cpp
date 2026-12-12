struct Slot_1405F92A0
{
    char pad0[0x48];
};

void sub_00000001405F91C0(Slot_1405F92A0* pSlot);   // 0x00000001405F91C0

struct Slots_1405F92A0
{
    Slot_1405F92A0 tFirst;    // 0x00
    Slot_1405F92A0 tSecond;   // 0x48
    Slot_1405F92A0 tThird;    // 0x90
    Slot_1405F92A0 tFourth;   // 0xD8
    Slot_1405F92A0 tFifth;    // 0x120
};

// 0x00000001405F92A0
void sub_00000001405F92A0(Slots_1405F92A0* pSlots)
{
    sub_00000001405F91C0(&pSlots->tFifth);
    sub_00000001405F91C0(&pSlots->tFourth);
    sub_00000001405F91C0(&pSlots->tThird);
    sub_00000001405F91C0(&pSlots->tSecond);
    sub_00000001405F91C0(&pSlots->tFirst);
}
