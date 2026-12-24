// Under the table lock, clears the active slot whose key at +0x14 matches.
long sub_00000001414B7460();   // 0x00000001414B7460
void sub_00000001414B7490();   // 0x00000001414B7490

struct Unk1414B0B00
{
    bool bActive;           // 0x00
    char unk0x01[0x13];
    int nKey;               // 0x14
    char unk0x18[0x23F0];
};
extern Unk1414B0B00 g_0000000141C5BC00[4];   // 0x0000000141C5BC00
// iblis: differs the tree's Slot_1414B0D10 is a partial 0x14-byte view; the loop needs the full 0x2408-byte slot stride and the key at +0x14

// 0x00000001414B0B00
void sub_00000001414B0B00(int nKey)
{
    if (sub_00000001414B7460())
        return;
    for (int i = 0; i < 4; ++i)
    {
        Unk1414B0B00* pSlot = &g_0000000141C5BC00[i];
        if (pSlot->bActive && pSlot->nKey == nKey)
        {
            pSlot->nKey = 0;
            pSlot->bActive = false;
            break;
        }
    }
    sub_00000001414B7490();
}
