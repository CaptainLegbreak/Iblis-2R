struct Object_14058A390
{
    ~Object_14058A390();   // 0x000000014058A390
    char pad0[0x48];
};


struct Slots_14058A470
{
    Object_14058A390 tFirst;    // 0x00
    Object_14058A390 tSecond;   // 0x48
    Object_14058A390 tThird;    // 0x90
    Object_14058A390 tFourth;   // 0xD8
    Object_14058A390 tFifth;    // 0x120
};

// 0x000000014058A470
void sub_000000014058A470(Slots_14058A470* pSlots)
{
    (&pSlots->tFifth)->~Object_14058A390();
    (&pSlots->tFourth)->~Object_14058A390();
    (&pSlots->tThird)->~Object_14058A390();
    (&pSlots->tSecond)->~Object_14058A390();
    (&pSlots->tFirst)->~Object_14058A390();
}
