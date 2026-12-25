struct D2GameStrc;
struct Unit {
    int type;
    int classId;
    int id;
};
struct D2QuestDataStrc {
    int id;
    D2GameStrc* pGame;
    unsigned char reserved;
    bool bNotIntro;
    unsigned char unused;
    unsigned char nState;
    unsigned char padding[8];
    unsigned char nStatusFlags;
    unsigned char extra[31];
    int playerIds[32];
    unsigned short playerCount;
};
struct Event {
    unsigned char reserved[24];
    Unit* player;
};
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
int VisitPlayer(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x00000001403EB8F0

struct PList { int playerIds[32]; unsigned short playerCount; };
template<class Q, class E> inline void Remove1(Q* quest, E* event)
{
    int id = !event->player ? -1 : event->player->id;
    PList* list = reinterpret_cast<PList*>(&quest->playerIds[0]);
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}
// 0x1403EC390
void sub_00000001403EC390(D2QuestDataStrc* quest, Event* event)
{
    Remove1(quest, event);
    if (quest->bNotIntro) {
        QUESTS_SetState_Inline(quest, 3);
        quest->nStatusFlags = 0;
        quest->nState = 1;
        SUNIT_IterateUnitsOfType(quest->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
}
