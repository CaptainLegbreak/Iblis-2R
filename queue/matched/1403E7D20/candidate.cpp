struct Game_1403E7D20
{
    unsigned char aUnknown00[0x106];
    unsigned char nField106;            // 0x106
};

struct Unit_1403E7D20
{
    int nType;                          // 0x00
    int nClassId;                       // 0x04
};

struct Event_1403E7D20
{
    void* aUnknown00[2];
    Unit_1403E7D20* pTarget;            // 0x10
};

struct QuestData_1403E7D20
{
    unsigned char bPending;             // 0x00
    unsigned char aUnknown01[0x53];
    unsigned char nField54;             // 0x54
    unsigned char nField55;             // 0x55
};

struct Quest_1403E7D20
{
    void* pCallbacks;                   // 0x00
    Game_1403E7D20* pGame;              // 0x08
    unsigned char aUnknown10[3];
    unsigned char nLastState;           // 0x13
    unsigned char aUnknown14[8];
    unsigned char nFlags;               // 0x1C
    unsigned char aUnknown1D[3];
    QuestData_1403E7D20 tData;          // 0x20
};

void sub_00000001403E7B30();   // 0x00000001403E7B30
// iblis: differs this unit's own view of the types; same registers and sizes
void SUNIT_IterateUnitsOfType(Game_1403E7D20* pGame, int nType, void* pArg, void (*pfnVisit)());   // 0x000000014032D5F0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001403E6B70(Quest_1403E7D20* pQuest, QuestData_1403E7D20* pData, Event_1403E7D20* pEvent);   // 0x00000001403E6B70

// On an event whose target is of class 367: resets the pending quest state for all players, then starts the follow-up
// step when the game's value at 0x106 is 1 and the quest is in the matching state.
// 0x00000001403E7D20
void sub_00000001403E7D20(Quest_1403E7D20* pQuest, Event_1403E7D20* pEvent)
{
    int nClassId = !pEvent->pTarget ? -1 : pEvent->pTarget->nClassId;
    if (static_cast<unsigned short>(nClassId) != 367)
        return;
    QuestData_1403E7D20* pData = &pQuest->tData;
    if (pData->bPending == 1)
    {
        pQuest->nFlags = 0;
        pQuest->nLastState = 1;
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, sub_00000001403E7B30);
        pData->bPending = 0;
    }
    if (pQuest->pGame->nField106 == 1)
        return;
    if (pData->nField54 && !pData->nField55)
        sub_00000001403E6B70(pQuest, pData, pEvent);
}
