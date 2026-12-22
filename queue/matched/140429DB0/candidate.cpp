extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Args;
struct Quest;
struct QuestNpcFilter;
struct State;
struct Unit;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140429DB0
{
    char aUnk00[0x10C - 0x0];
    unsigned short n10C;                    // 0x10C
    char aUnk10E[0x118 - 0x10E];
    double d118;                            // 0x118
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
    QuestState_140429DB0 tState;            // 0x20
    char unk0x140[0x270 - 0x140];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001404288F0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404288F0
void sub_0000000140428B10(State* state,Args* args);   // 0x0000000140428B10
void sub_0000000140428C20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140428C20
void sub_0000000140429170(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140429170
bool sub_0000000140429310(Quest* pQuestData);   // 0x0000000140429310
bool sub_00000001404293B0(QuestNpcFilter* quest, short npc, Unit* player);   // 0x00000001404293B0
void sub_0000000140429920(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140429920
void sub_0000000140429D00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140429D00
extern QuestDialogChain g_00000001419F5B50;   // 0x00000001419F5B50

// Quest init (quest 5): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140429DB0
void sub_0000000140429DB0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[3] = sub_0000000140429170;
    pQuest->apfCallbacks[11] = sub_00000001404288F0;
    pQuest->apfCallbacks[0] = sub_0000000140428C20;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140428B10;
    pQuest->apfCallbacks[8] = sub_0000000140429920;
    pQuest->apfCallbacks[13] = sub_0000000140429D00;
    pQuest->dialogChains = &g_00000001419F5B50;
    pQuest->pfUnitFilter = sub_00000001404293B0;
    pQuest->pfnCallback = sub_0000000140429310;
    pQuest->nQuest = 5;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->pfFilter = nullptr;
    pQuest->tState = QuestState_140429DB0();
    pQuest->nQuestFilter = 3;
    QuestState_140429DB0* pState = &pQuest->tState;
    pState->n10C = 0;
}
