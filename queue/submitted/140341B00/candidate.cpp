struct D2GameStrc;
struct Event {
    unsigned char reserved[40];
    int x;
    int unused;
    int newLevel;
};
struct D2QuestDataStrc {
    void* callbacks;
    D2GameStrc* pGame;
    unsigned char reserved[3];
    unsigned char nState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char nStatusFlags;
    unsigned char data[137];
    unsigned char bA6;
    unsigned char entering;
    unsigned char entered;
};
struct D2UnitStrc;
int VisitPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140340DF0
int UpdatePlayer(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140340B10
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}

// 0x140341B00
void sub_0000000140341B00(D2QuestDataStrc* quest, Event* event)
{
    int level = event->newLevel;
    if (event->x == 109 && quest->stage == 2) {
        QUESTS_SetState_Inline(quest, 3);
        SUNIT_IterateUnitsOfType(quest->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    if (level == 121) {
        if (quest->nState == 1) {
            quest->nStatusFlags = 0;
            quest->nState = 2;
            SUNIT_IterateUnitsOfType(quest->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
            quest->bA6 = 0;
        }
    } else if (level < 121 || level > 124) {
        return;
    }
    quest->entering = 0;
    quest->entered = 1;
}

