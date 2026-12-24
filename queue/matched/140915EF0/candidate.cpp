struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

struct Slot_140915EF0
{
    char aData[0xB0];
};

struct Panel_140915EF0
{
    char _unk0x000[0x248];
    Slot_140915EF0 tFirst;          // 0x248
    Slot_140915EF0 tSecond;         // 0x2F8
    Slot_140915EF0 tThird;          // 0x3A8
    Slot_140915EF0 aRest[4];        // 0x458
};

struct Source_140915EF0
{
    char _unk0x000[0x348];
    char aSettings[0x10];           // 0x348
};

// Applies the source's settings block to each of the panel's seven slots.
// 0x0000000140915EF0
void sub_0000000140915EF0(Panel_140915EF0* pPanel, Source_140915EF0* pSource)
{
    void* pSettings = pSource->aSettings;
    ((Target_14090D9E0*)(&pPanel->tFirst))->sub_000000014090D9E0((Owner_14090DE10*)pSettings);
    ((Target_14090D9E0*)(&pPanel->tSecond))->sub_000000014090D9E0((Owner_14090DE10*)pSettings);
    ((Target_14090D9E0*)(&pPanel->tThird))->sub_000000014090D9E0((Owner_14090DE10*)pSettings);
    for (int i = 0; i < 4u; ++i)
        ((Target_14090D9E0*)(&pPanel->aRest[i]))->sub_000000014090D9E0((Owner_14090DE10*)pSettings);
}
