// Under the table lock, clears the active slot whose key at +0x14 matches.
long sub_0000000141545AA0();   // 0x0000000141545AA0
void sub_0000000141545AD0();   // 0x0000000141545AD0

struct Unk14153F140
{
    bool bActive;           // 0x00
    char unk0x01[0x13];
    int nKey;               // 0x14
    char unk0x18[0x23F0];
};
extern Unk14153F140 g_0000000141D4AE00[4];   // 0x0000000141D4AE00
// iblis: differs the tree's Slot_14153F350 is a partial 0x14-byte view; the loop needs the full 0x2408-byte slot stride and the key at +0x14

// 0x000000014153F140
void sub_000000014153F140(int nKey)
{
    if (sub_0000000141545AA0())
        return;
    for (int i = 0; i < 4; ++i)
    {
        Unk14153F140* pSlot = &g_0000000141D4AE00[i];
        if (pSlot->bActive && pSlot->nKey == nKey)
        {
            pSlot->nKey = 0;
            pSlot->bActive = false;
            break;
        }
    }
    sub_0000000141545AD0();
}
