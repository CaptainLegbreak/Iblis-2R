extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Args;
struct Bits;
struct D2BitBufferStrc;
struct Event;
struct Quest;
struct State;
struct State_14038C450;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14038D000
{
    char aUnk00[0x80 - 0x0];
    unsigned short n80;                     // 0x80
    char aUnk82[0x90 - 0x82];
    double d90;                             // 0x90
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
    QuestState_14038D000 tState;            // 0x20
    char unk0xB8[0x270 - 0xB8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140387C90(State* state,Args* args);   // 0x0000000140387C90
bool sub_000000014038C140(D2QuestDataStrc* pQuest, void* pUnused1, void* pUnused2, D2BitBufferStrc* pFlags, unsigned char* pStatus);   // 0x000000014038C140
void sub_000000014038C310(Quest* quest, Event* event);   // 0x000000014038C310
bool sub_000000014038C450(State_14038C450* pState);   // 0x000000014038C450
void sub_000000014038C4E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038C4E0
void sub_000000014038C660(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038C660
void ACT5Q4_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e);   // 0x000000014038CBF0
bool sub_000000014038CD40(State* state,unsigned short id,void*,Bits* bits);   // 0x000000014038CD40
void sub_000000014038CE30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038CE30
void sub_000000014038CF70(Quest* quest, Event* event);   // 0x000000014038CF70
extern QuestDialogChain g_00000001419F1310;   // 0x00000001419F1310

// Quest init (quest 38): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014038D000
void sub_000000014038D000(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140387C90;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_000000014038CF70;
    pQuest->apfCallbacks[8] = ACT5Q4_Callback08_MonsterKilled;
    pQuest->apfCallbacks[0] = sub_000000014038C660;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_000000014038C310;
    pQuest->apfCallbacks[11] = sub_000000014038C4E0;
    pQuest->apfCallbacks[13] = sub_000000014038CE30;
    pQuest->dialogChains = &g_00000001419F1310;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->tState = QuestState_14038D000();
    pQuest->pfFilter = sub_000000014038C140;
    pQuest->pfUnitFilter = sub_000000014038CD40;
    pQuest->pfnCallback = sub_000000014038C450;
    pQuest->nQuest = 38;
    pQuest->nQuestFilter = 35;
    QuestState_14038D000* pState = &pQuest->tState;
    pState->n80 = 0;
}
