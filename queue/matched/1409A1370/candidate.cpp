// Applies the source's settings block to each of the six slots.
struct Slot_00000001409A1370
{
    char unk0x00[0xB0];
};

struct Owner_00000001409A1370
{
    char unk0x00[0x18];
    Slot_00000001409A1370 aSlots[6];   // 0x18
};

struct Source_00000001409A1370
{
    char unk0x00[0x348];
    char tSettings[8];   // 0x348
};

struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};

// 0x00000001409A1370
void sub_00000001409A1370(Owner_00000001409A1370* pThis, Source_00000001409A1370* pSource)
{
    for (unsigned int i = 0; i < 6; ++i)
    {
        ((Target_140980580*)(&pThis->aSlots[(int)i]))->sub_0000000140980580((Owner_1409809B0*)pSource->tSettings);
    }
}
