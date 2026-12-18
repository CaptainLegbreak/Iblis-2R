// 0x000000014040CF80  Source/D2Game/Player/PlrMsgCheats.cpp
// The "objectdensity" cheat handler (D2R-only): runs 0x140510A10 in the player's room with its argument, read as a
// number, when it is positive and below the data set's limit (0x14038FC70). Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_000000014038FC70(unsigned char nDataSet);   // 0x000000014038FC70
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_0000000140510A10(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nDensity);   // 0x0000000140510A10

// 0x000000014040CF80
int PLRMSGCHEATS_CheatObjectdensity(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nDensity = sub_00000001412DA3A4(szArgs);
    if (nDensity < sub_000000014038FC70(pGame->nDataSet) && nDensity > 0)
    {
        sub_0000000140510A10(pGame, UNITS_GetRoom(pPlayer), nDensity);
        return 1;
    }

    return 0;
}
