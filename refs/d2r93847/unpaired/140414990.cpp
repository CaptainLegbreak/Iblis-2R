// 0x0000000140414990  Source/D2Game/Player/PlrMsgCheats.cpp
// A Chronicle cheat handler (D2R-only): runs the chronicleFillSets, chronicleWipe and chronicleFillRunewords handlers
// in turn with its own arguments. Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2GameStrc;
struct D2UnitStrc;

int PLRMSGCHEATS_CheatChronicleFillSets(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x0000000140414BB0
int PLRMSGCHEATS_CheatChronicleWipe(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x0000000140414D70
int PLRMSGCHEATS_CheatChronicleFillRunewords(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x00000001404149E0

// 0x0000000140414990
int PLRMSGCHEATS_CheatChronicleFillUniques(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    PLRMSGCHEATS_CheatChronicleFillSets(pGame, pPlayer, szArgs);
    PLRMSGCHEATS_CheatChronicleWipe(pGame, pPlayer, szArgs);
    PLRMSGCHEATS_CheatChronicleFillRunewords(pGame, pPlayer, szArgs);
    return 1;
}
