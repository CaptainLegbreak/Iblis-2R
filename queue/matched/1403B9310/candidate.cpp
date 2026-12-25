struct D2QuestDataStrc;
struct QuestControl {
    D2QuestDataStrc* first;
};
struct Game {
    unsigned char data[8664];
    QuestControl* quests;
};
struct D2QuestDataStrc {
    int id;
    Game* pGame;
    unsigned char reserved;
    unsigned char bNotIntro;
    unsigned char state;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[155];
    unsigned char pending;
    unsigned char remaining[591];
    bool (*volatile activate)(D2QuestDataStrc*);
    D2QuestDataStrc* next;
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

// 0x1403B9310
bool sub_00000001403B9310(D2QuestDataStrc* quest)
{
    if (!quest->stage && quest->bNotIntro == 1)
        QUESTS_SetState_Inline(quest, 1);

    QuestControl* control = quest->pGame->quests;
    if (control) {
        for (D2QuestDataStrc* other = control->first; other; other = other->next) {
            if (other->id == 10)
                return other->activate(other);
        }
    }
    return true;
}
