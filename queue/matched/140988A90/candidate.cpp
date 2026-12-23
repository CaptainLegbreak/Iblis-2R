struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};

struct Slot_140988A90
{
    char aData[0xB0];
};

struct Panel_140988A90
{
    char _unk0x000[0x248];
    Slot_140988A90 tFirst;          // 0x248
    Slot_140988A90 tSecond;         // 0x2F8
    Slot_140988A90 tThird;          // 0x3A8
    Slot_140988A90 aRest[4];        // 0x458
};

struct Source_140988A90
{
    char _unk0x000[0x348];
    char aSettings[0x10];           // 0x348
};

// Applies the source's settings block to each of the panel's seven slots.
// 0x0000000140988A90
void sub_0000000140988A90(Panel_140988A90* pPanel, Source_140988A90* pSource)
{
    void* pSettings = pSource->aSettings;
    ((Target_140980580*)(&pPanel->tFirst))->sub_0000000140980580((Owner_1409809B0*)pSettings);
    ((Target_140980580*)(&pPanel->tSecond))->sub_0000000140980580((Owner_1409809B0*)pSettings);
    ((Target_140980580*)(&pPanel->tThird))->sub_0000000140980580((Owner_1409809B0*)pSettings);
    for (int i = 0; i < 4u; ++i)
        ((Target_140980580*)(&pPanel->aRest[i]))->sub_0000000140980580((Owner_1409809B0*)pSettings);
}
