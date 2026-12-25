struct QuestGame_14031BB80;
int FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80

struct QuestData_1403E6A50
{
    char aUnknown00[8];
    QuestGame_14031BB80* pGame;             // 0x08
    char aUnknown10;
    bool bActive;                           // 0x11
    char aUnknown12[2];
    unsigned char nState;                   // 0x14
};

// Puts the quest in its first state once it is active.
// 0x00000001403E6A50
bool sub_00000001403E6A50(QuestData_1403E6A50* pQuest)
{
    if (pQuest->nState == 0 && pQuest->bActive == 1)
    {
        char szMessage[128];
        pQuest->nState = 1;
        FormatText_140093210(szMessage, "changing state to %d\n", 1);
        QUESTS_StateDebug(pQuest->pGame, szMessage);
    }
    return true;
}
