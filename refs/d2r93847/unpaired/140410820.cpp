// 0x0000000140410820  Source/D2Game/Player/PlrMsgCheats.cpp
// The "texttest" cheat handler (D2R-only): runs the quest command 0x1405145E0 with the fixed arguments "e4\n".
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001405145E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x00000001405145E0

// 0x0000000140410820
int PLRMSGCHEATS_CheatTexttest(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szCommand[] = "e4\n";
    sub_00000001405145E0(pGame, pPlayer, szCommand);
    return 1;
}
