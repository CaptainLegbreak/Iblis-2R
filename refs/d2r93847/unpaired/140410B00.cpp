// 0x0000000140410B00  Source/D2Game/Player/PlrMsgCheats.cpp
// The "attackinfo" cheat handler (D2R-only): sets the player's stats 0x43, 0x44 and 0x69 to its argument, read as a
// number, and sends each to the player's client (0x1404782B0). Handler signature as the cheat table's other entries
// use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_00000001404782B0(D2ClientStrc* pClient, unsigned short nStatId, int nValue, unsigned short nLayer);   // 0x00000001404782B0

// 0x0000000140410B00
int PLRMSGCHEATS_CheatAttackinfo(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nValue = sub_00000001412DA3A4(szArgs);
    const int nStat1 = 0x43;
    const int nStat2 = 0x44;
    const int nStat3 = 0x69;
    STATLIST_SetUnitStat(pPlayer, nStat1, nValue, 0);
    STATLIST_SetUnitStat(pPlayer, nStat2, nValue, 0);
    STATLIST_SetUnitStat(pPlayer, nStat3, nValue, 0);
    const unsigned short nLayer = 0;
    sub_00000001404782B0(SUNIT_GetClientFromPlayer(pPlayer), nStat1, nValue, nLayer);
    sub_00000001404782B0(SUNIT_GetClientFromPlayer(pPlayer), nStat2, nValue, nLayer);
    sub_00000001404782B0(SUNIT_GetClientFromPlayer(pPlayer), nStat3, nValue, nLayer);
    return 1;
}
