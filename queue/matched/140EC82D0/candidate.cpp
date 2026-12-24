struct Slot_140EC82D0
{
    char aData[0x78];
};

struct Owner_140EC82D0
{
    char pad00[0xD0];
    Slot_140EC82D0 aSlots[2];   // 0xD0
    char pad1C0[0x8];
    Slot_140EC82D0 tExtra;      // 0x1C8
};

void sub_0000000140EE5D50(Slot_140EC82D0* pSlot);   // 0x0000000140EE5D50

// 0x0000000140EC82D0
void sub_0000000140EC82D0(Owner_140EC82D0* pOwner)
{
    sub_0000000140EE5D50(&pOwner->tExtra);
    for (int i = 0; i < 2; ++i)
        sub_0000000140EE5D50(&pOwner->aSlots[i]);
}
