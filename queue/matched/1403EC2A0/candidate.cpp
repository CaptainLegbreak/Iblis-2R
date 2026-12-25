struct D2GameStrc;
struct D2QuestDataStrc {
    void* callbacks;
    D2GameStrc* pGame;
    unsigned char state;
    bool bNotIntro;
    unsigned char lastState;
    unsigned char nState;
    unsigned char unknown20[8];
    unsigned char nStatusFlags;
    unsigned char unknown29[31];
    int playerIds[32];
    unsigned short playerCount;
};
struct Unit {
    int type;
    int classId;
    int id;
};
struct QuestEvent {
    void* unknown[3];
    Unit* player;
};
struct D2UnitStrc;
int VisitPlayer(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403EB8F0
struct D2UnitStrc;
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

// 0x1403EC2A0
void ACT3Q1_Callback04_ItemPickedUp(D2QuestDataStrc* quest, QuestEvent* event)
{
    if (!quest->bNotIntro)
        return;
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(quest->pGame), "tome acquired");
    quest->nStatusFlags = 0;
    quest->nState = 2;
    SUNIT_IterateUnitsOfType(quest->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    QUESTS_SetState_Inline(quest, 4);
    int id = -1;
    if (event->player)
        id = event->player->id;
    if (quest->playerCount >= 32)
        return;
    for (int index = 0; index < quest->playerCount; ++index) {
        if (quest->playerIds[index] == id)
            return;
    }
    quest->playerIds[quest->playerCount] = id;
    ++quest->playerCount;
}
