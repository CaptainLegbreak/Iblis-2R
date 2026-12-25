struct QuestGame_14031BB80;
int FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80

struct QuestData_1403ED5B0
{
    char aUnknown00[8];
    QuestGame_14031BB80* pGame;             // 0x08
    char aUnknown10;
    bool bActive;                           // 0x11
    char aUnknown12[2];
    unsigned char nState;                   // 0x14
};

struct QuestArg_1403ED5B0
{
    char aUnknown00[0x30];
    int nLevelId;                           // 0x30
};

// Puts the quest back in its first state when the player comes to level 0x4D before the third state.
// 0x00000001403ED5B0
void sub_00000001403ED5B0(QuestData_1403ED5B0* pQuest, QuestArg_1403ED5B0* pArg)
{
    if (pArg->nLevelId == 0x4D && pQuest->bActive && pQuest->nState < 3)
    {
        char szMessage[128];
        pQuest->nState = 1;
        FormatText_140093210(szMessage, "changing state to %d\n", 1);
        QUESTS_StateDebug(pQuest->pGame, szMessage);
    }
}
