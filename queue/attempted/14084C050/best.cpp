struct Slot_14084C050
{
    char aData[0x48];   // 0x00
};

struct Owner_14084C050
{
    char pad0[0x10];                // 0x00
    Slot_14084C050 aSlots[5];       // 0x10
};

void sub_00000001405F91C0(Slot_14084C050* pSlot);   // 0x00000001405F91C0

// 0x000000014084C050
void sub_000000014084C050(Owner_14084C050* pOwner)
{
    Slot_14084C050* pSlots = pOwner->aSlots;
    sub_00000001405F91C0(&pSlots[4]);
    sub_00000001405F91C0(&pSlots[3]);
    sub_00000001405F91C0(&pSlots[2]);
    sub_00000001405F91C0(&pSlots[1]);
    sub_00000001405F91C0(&pSlots[0]);
}
