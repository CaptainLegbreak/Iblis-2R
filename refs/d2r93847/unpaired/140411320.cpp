// 0x0000000140411320  Source/D2Game/Player/PlrMsgCheats.cpp
// The "ear" cheat handler (D2R-only): runs 0x1404189A0 for every player of the game.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001404189A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404189A0

// 0x0000000140411320
int PLRMSGCHEATS_CheatEar(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, (QUESTUNITITERATE)sub_00000001404189A0);
    return 1;
}
