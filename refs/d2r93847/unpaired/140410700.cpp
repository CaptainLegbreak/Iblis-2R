// 0x0000000140410700  Source/D2Game/Player/PlrMsgCheats.cpp
// The "save" cheat handler (D2R-only): switches 0x140516810 on with "1" or off with "0"; anything else is refused.
// Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

void QUESTS_SetQuestDebugFlag(int bOn);   // 0x0000000140516810

// 0x0000000140410700
int PLRMSGCHEATS_CheatSave(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    if (szArgs[0] == '1')
    {
        QUESTS_SetQuestDebugFlag(1);
        return 1;
    }

    if (szArgs[0] == '0')
    {
        QUESTS_SetQuestDebugFlag(0);
        return 1;
    }

    return 0;
}
