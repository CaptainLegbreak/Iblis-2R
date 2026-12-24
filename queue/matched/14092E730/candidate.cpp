// Applies the source's settings block to each of the six slots.
struct Slot_000000014092E730
{
    char unk0x00[0xB0];
};

struct Owner_000000014092E730
{
    char unk0x00[0x18];
    Slot_000000014092E730 aSlots[6];   // 0x18
};

struct Source_000000014092E730
{
    char unk0x00[0x348];
    char tSettings[8];   // 0x348
};

struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

// 0x000000014092E730
void sub_000000014092E730(Owner_000000014092E730* pThis, Source_000000014092E730* pSource)
{
    for (unsigned int i = 0; i < 6; ++i)
    {
        ((Target_14090D9E0*)(&pThis->aSlots[(int)i]))->sub_000000014090D9E0((Owner_14090DE10*)pSource->tSettings);
    }
}
