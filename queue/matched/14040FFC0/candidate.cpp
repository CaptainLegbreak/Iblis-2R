extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Quest;
struct QuestEvent;
struct Unit_14040F5F0;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14040FFC0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    char aUnk02[0x8 - 0x2];
    void* n08;                              // 0x08
    unsigned char n10;                      // 0x10
    char aUnk11[0x14 - 0x11];
    int aUnk14[(0x18 - 0x14) / 4];
};

struct D2QuestDataStrc
{
    char unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    unsigned char nSeqId;                   // 0x15
    char unk0x16[0x18 - 0x16];
    int nQuestFilter;                       // 0x18
    char unk0x1C[0x20 - 0x1C];
    QuestState_14040FFC0 tState;            // 0x20
    char unk0x38[0x270 - 0x38];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140408F50();   // 0x0000000140408F50
bool sub_000000014040F5F0(void* pGame, unsigned short nId, void* pUnused, Unit_14040F5F0* pUnit);   // 0x000000014040F5F0
void sub_000000014040F660(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040F660
void sub_000000014040F880(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040F880
void ACT2Q5_Callback08_MonsterKilled(Quest* quest, QuestEvent* event);   // 0x000000014040FE30
void sub_000000014040FF20(Quest* quest, QuestEvent* event);   // 0x000000014040FF20
void sub_000000014040FF40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040FF40
extern QuestDialogChain g_00000001419F3FA0;   // 0x00000001419F3FA0

// Quest init (quest 13): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014040FFC0
void sub_000000014040FFC0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_00000001419F3FA0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 2;
    pQuest->tState = QuestState_14040FFC0();
    pQuest->pfUnitFilter = sub_000000014040F5F0;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_000000014040FF20;
    pQuest->nQuest = 13;
    pQuest->pfFilter = nullptr;
    QuestState_14040FFC0* pState = &pQuest->tState;
    pState->n00 = 0;
    pState->n01 = 0;
    pState->n10 = 0;
    pQuest->apfCallbacks[0] = sub_000000014040F660;
    pQuest->apfCallbacks[11] = sub_000000014040F880;
    pState->n08 = nullptr;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140408F50;
    pQuest->apfCallbacks[13] = sub_000000014040FF40;
    pQuest->apfCallbacks[8] = (QuestCallback)ACT2Q5_Callback08_MonsterKilled;
}
