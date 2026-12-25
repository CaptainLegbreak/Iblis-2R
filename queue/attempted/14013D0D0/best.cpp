// Whether the item may go to the advanced stash: only while that stash is on, in a game mode whose flags allow it,
// and when its class has an advanced stash registration.
struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char nMode;                    // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern char g_0000000141DDF018;   // 0x0000000141DDF018
bool UI_HasAdvancedStashRegistrationForItemClass(unsigned int nClass);   // 0x000000014013E600

struct ModeFlags_14013D0D0
{
    unsigned int bFirst : 1;
    unsigned int bAdvancedStash : 1;
    unsigned int bThird : 1;
    unsigned int bFourth : 1;
};
struct ModeTable_14013D0D0
{
    ModeFlags_14013D0D0 aModes[4];
};

struct Item_14013D0D0
{
    int nUnitType;                          // 0x00
    unsigned int nClassId;                  // 0x04
};

// 0x000000014013D0D0
bool sub_000000014013D0D0(Item_14013D0D0* pItem)
{
    if (!g_0000000141DDF018)
        return false;
    static const ModeTable_14013D0D0 s_tTable = { { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 1, 1, 1, 1 } } };
    ModeTable_14013D0D0 tTable = s_tTable;
    unsigned char nMode = g_0000000141D22448->nMode;
    if ((unsigned char)(nMode - 1) > 2)
        return false;
    if (!tTable.aModes[nMode].bAdvancedStash)
        return false;
    unsigned int nClass = pItem ? pItem->nClassId : -1;
    if (!UI_HasAdvancedStashRegistrationForItemClass(nClass))
        return false;
    return true;
}
