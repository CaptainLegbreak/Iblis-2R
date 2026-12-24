extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Holder_14033CB40;
struct Quest;
struct State_14033CB40;
struct Unit_14033CB40;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14033CE30
{
    char aUnk00[0x80 - 0x0];
    unsigned short n80;                     // 0x80
    char aUnk82[0x02];
    char aUnk84[0x160 - 0x84];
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
    QuestState_14033CE30 tState;            // 0x20
    char unk0x180[0x270 - 0x180];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014033BF00(Quest* quest, Event* event);   // 0x000000014033BF00
void sub_000000014033BDE0(Quest* quest, Event* event);   // 0x000000014033BDE0
void sub_000000014033C290(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033C290
void sub_000000014033C940(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033C940
void sub_000000014033C700(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033C700
bool sub_000000014033CB40(State_14033CB40* pState, short nSkill, Unit_14033CB40* pUnit, Holder_14033CB40* pHolder);   // 0x000000014033CB40
void sub_000000014033CCE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033CCE0
void sub_000000014033CD20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033CD20
extern QuestDialogChain g_0000000141901A60;   // 0x0000000141901A60

struct State;
struct Args;
void sub_000000014033C540(State* state, Args* args);   // 0x000000014033C540
struct State_14033CC50;
bool sub_000000014033CC50(State_14033CC50* pState);   // 0x000000014033CC50

// Quest init (quest 36): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014033CE30
void sub_000000014033CE30(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014033C540;
    pQuest->apfCallbacks[3] = sub_000000014033C940;
    pQuest->apfCallbacks[8] = sub_000000014033C700;
    pQuest->apfCallbacks[0] = sub_000000014033C290;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_000000014033BDE0;
    pQuest->apfCallbacks[11] = (QuestCallback)sub_000000014033BF00;
    pQuest->apfCallbacks[13] = sub_000000014033CD20;
    pQuest->apfCallbacks[14] = sub_000000014033CCE0;
    pQuest->dialogChains = &g_0000000141901A60;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_14033CE30();
    pQuest->nQuest = 36;
    pQuest->nSeqId = 4;
    pQuest->nQuestFilter = 33;
    pQuest->pfUnitFilter = sub_000000014033CB40;
    pQuest->pfFilter = nullptr;
    pQuest->pfnCallback = sub_000000014033CC50;
    pQuest->tState.n80 = 0;

}
