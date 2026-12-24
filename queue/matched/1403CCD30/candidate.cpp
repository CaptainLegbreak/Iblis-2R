extern "C" int memcmp(const void*, const void*, unsigned __int64);
struct Unit;
struct Event {
    void* reserved[2];
    Unit* item;
};
struct D2QuestDataStrc {
    unsigned char reserved[17];
    unsigned char bNotIntro;
    unsigned char padding[2];
    unsigned char state;
    unsigned char data[82];
    unsigned char ready;
    unsigned char padding2[7];
    unsigned char completed;
    unsigned char padding3[52];
    int itemCount;
};
int ITEMS_GetBaseCode(Unit*); // 0x1402275A0
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*); // 0x1403CCBD0

// 0x1403CCD30
void sub_00000001403CCD30(D2QuestDataStrc* quest, Event* event)
{
    if (!quest->bNotIntro || quest->state == 6)
        return;
    int code = ITEMS_GetBaseCode(event->item);
    if (code == 543452002 || code == 544435042)
        --quest->itemCount;
    const int empty = 0;
    if (memcmp(&quest->itemCount, &empty, sizeof(empty)) == 0 &&
        quest->state <= 5 && quest->completed != 1 && quest->ready == 1) {
        QUESTS_StateDebug_Inline(quest, 3);
        ACT1Q4_ResetInifussTree(quest);
    }
}
