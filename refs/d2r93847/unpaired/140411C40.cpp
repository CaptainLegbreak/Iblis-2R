// 0x0000000140411C40  Source/D2Game/Player/PlrMsgCheats.cpp
// The "townshrine" cheat handler (D2R-only): plays the quest effect its argument, read as a number, names (0-19,
// 0x140517DB0), or reports the valid range (0x1404F21E0) and refuses. Handler signature as the cheat table's other
// entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0

// 0x0000000140411C40
int PLRMSGCHEATS_CheatTownshrine(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const unsigned int nQuestFx = sub_00000001412DA3A4(szArgs);
    if (nQuestFx <= 19)
    {
        QUESTS_TriggerFX(pGame, (unsigned char)nQuestFx);
        return 1;
    }

    char szMessage[256];
    SStrPrintf(szMessage, sizeof(szMessage), "QuestFx should be (0-%d).", 19);
    sub_00000001404F21E0(pGame, szMessage, 1);
    return 0;
}
