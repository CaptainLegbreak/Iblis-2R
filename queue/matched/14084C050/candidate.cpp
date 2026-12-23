struct Object_1405F91C0
{
    ~Object_1405F91C0();   // 0x00000001405F91C0
    char pad0[0x48];
};

struct Owner_14084C050
{
    char pad0[0x10];                // 0x00
    Object_1405F91C0 aSlots[5];       // 0x10
};


// 0x000000014084C050
void sub_000000014084C050(Owner_14084C050* pOwner)
{
    Object_1405F91C0* pSlots = pOwner->aSlots;
    (&pSlots[4])->~Object_1405F91C0();
    (&pSlots[3])->~Object_1405F91C0();
    (&pSlots[2])->~Object_1405F91C0();
    (&pSlots[1])->~Object_1405F91C0();
    (&pSlots[0])->~Object_1405F91C0();
}
