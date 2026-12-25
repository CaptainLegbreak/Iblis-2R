struct QuestGame_14031BB80;
int FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80

struct QuestData_1403CD4C0
{
    char aUnknown00[8];
    QuestGame_14031BB80* pGame;             // 0x08
    char aUnknown10[4];
    unsigned char nState;                   // 0x14
    char aUnknown15[0x6F - 0x15];
    bool bDone;                             // 0x6F
};
void ACT1Q4_ResetInifussTree(QuestData_1403CD4C0* pQuest);   // 0x00000001403CCBD0
// iblis: differs the same quest record, with only the fields this unit uses

// Puts the quest back in state 3 unless it is done or further on.
// 0x00000001403CD4C0
void sub_00000001403CD4C0(QuestData_1403CD4C0* pQuest)
{
    if (pQuest->bDone != 1 && pQuest->nState <= 5)
    {
        char szMessage[128];
        pQuest->nState = 3;
        FormatText_140093210(szMessage, "changing state to %d\n", 3);
        QUESTS_StateDebug(pQuest->pGame, szMessage);
        ACT1Q4_ResetInifussTree(pQuest);
    }
}
