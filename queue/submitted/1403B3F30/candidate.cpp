struct QuestContext {
    void* reserved;
    void* record;
};
struct D2GameStrc {
    unsigned char reserved[262];
    unsigned char objectTableIndex;
    unsigned char padding[137];
    QuestContext* actII;
};
struct D2QuestDataStrc {
    int id;
    D2GameStrc* pGame;
    unsigned char reserved[3];
    unsigned char nState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char nStatusFlags;
    unsigned char extra[6];
    bool timerStarted;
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
struct D2UnitStrc;
int VisitPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403B34D0
void sub_00000001403B3AA0(); // 0x1403B3AA0
struct Owner29A4E0;
void sub_00000001402527C0(unsigned char version,Owner29A4E0* owner);   // 0x00000001402527C0

// 0x1403B3F30
bool sub_00000001403B3F30(D2QuestDataStrc* quest)
{
    quest->nStatusFlags = 0;
    quest->nState = 1;
    SUNIT_IterateUnitsOfType(quest->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    if (!quest->state)
        QUESTS_SetState_Inline(quest, 1);
    D2GameStrc* pGame = quest->pGame;
    if (pGame->actII->record) {
        sub_00000001402527C0(pGame->objectTableIndex, (Owner29A4E0*)pGame->actII->record);
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_00000001403B3AA0));
        return true;
    }
    quest->timerStarted = true;
    return false;
}
