struct Object_1405F91C0
{
    ~Object_1405F91C0();   // 0x00000001405F91C0
    char pad0[0x48];
};


struct Slots_1405F92A0
{
    Object_1405F91C0 tFirst;    // 0x00
    Object_1405F91C0 tSecond;   // 0x48
    Object_1405F91C0 tThird;    // 0x90
    Object_1405F91C0 tFourth;   // 0xD8
    Object_1405F91C0 tFifth;    // 0x120
};

// 0x00000001405F92A0
void sub_00000001405F92A0(Slots_1405F92A0* pSlots)
{
    (&pSlots->tFifth)->~Object_1405F91C0();
    (&pSlots->tFourth)->~Object_1405F91C0();
    (&pSlots->tThird)->~Object_1405F91C0();
    (&pSlots->tSecond)->~Object_1405F91C0();
    (&pSlots->tFirst)->~Object_1405F91C0();
}
