// 0x0000000140414F90  Source/D2Game/Player/PlrMsgCheats.cpp
// The "remove runeword" cheat handler (D2R-only): runs 0x140425620 (action 0) on the player's client for the entry its
// argument, read as a number, names. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140425620(D2ClientStrc* pClient, unsigned char nAction, int nId);   // 0x0000000140425620

// 0x0000000140414F90
int PLRMSGCHEATS_CheatChronicleRemoveRune(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nId = sub_00000001412DA3A4(szArgs);
    sub_0000000140425620(SUNIT_GetClientFromPlayer(pPlayer), 0, nId);
    return 1;
}
