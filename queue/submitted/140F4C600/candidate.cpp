struct Slot_140F4C600
{
    char aData[0x78];
};

struct Owner_140F4C600
{
    char pad00[0xD0];
    Slot_140F4C600 aSlots[2];   // 0xD0
    char pad1C0[0x8];
    Slot_140F4C600 tExtra;      // 0x1C8
};

void sub_0000000140F6A080(Slot_140F4C600* pSlot);   // 0x0000000140F6A080

// 0x0000000140F4C600
void sub_0000000140F4C600(Owner_140F4C600* pOwner)
{
    sub_0000000140F6A080(&pOwner->tExtra);
    for (int i = 0; i < 2; ++i)
        sub_0000000140F6A080(&pOwner->aSlots[i]);
}
