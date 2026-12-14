// The slot table constructor; the build calls it with no arguments, since the table is at a fixed address.
void sub_00000001401619A0();   // 0x00000001401619A0
struct Slot_140527E20 { ~Slot_140527E20(); unsigned char pad[0x1c8]; };   // 0x0000000140161DA0
struct Tail_140527E20 { ~Tail_140527E20(); unsigned char pad[8]; };   // 0x0000000140085E30
struct SlotTable_140527E20
{
    SlotTable_140527E20() { sub_00000001401619A0(); }
    Slot_140527E20 aSlots[8];
    int nCount;
    int aPad[3];
    Tail_140527E20 tTail;
};
struct Game_140527E20 { unsigned char pad[0xeee8]; int nSelected; };
void sub_00000001401634B0(Slot_140527E20* pSlot);   // 0x00000001401634B0
Game_140527E20* sub_000000014085BA30();   // 0x000000014085BA30

static inline SlotTable_140527E20* GetSlotTable()
{
    static SlotTable_140527E20 s_tTable;
    return &s_tTable;
}

// 0x0000000140527E20
bool sub_0000000140527E20()
{
    SlotTable_140527E20* pTable = GetSlotTable();
    for (Slot_140527E20* pSlot = pTable->aSlots; pSlot != pTable->aSlots + 8; ++pSlot)
        sub_00000001401634B0(pSlot);
    sub_000000014085BA30()->nSelected = -1;
    return false;
}
