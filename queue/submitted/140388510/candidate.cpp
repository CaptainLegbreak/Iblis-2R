extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Holder_140388220;
struct Quest;
struct State_140388220;
struct Unit_140388220;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140388510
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
    QuestState_140388510 tState;            // 0x20
    char unk0x180[0x270 - 0x180];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001403876C0(Quest* quest, Event* event);   // 0x00000001403876C0
void sub_00000001403875A0(Quest* quest, Event* event);   // 0x00000001403875A0
void sub_00000001403879E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403879E0
void sub_0000000140388090(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140388090
void sub_0000000140387E50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140387E50
bool sub_0000000140388220(State_140388220* pState, short nSkill, Unit_140388220* pUnit, Holder_140388220* pHolder);   // 0x0000000140388220
void sub_00000001403883C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403883C0
void sub_0000000140388400(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140388400
extern QuestDialogChain g_00000001419F0AD0;   // 0x00000001419F0AD0

struct State;
struct Args;
void sub_0000000140387C90(State* state, Args* args);   // 0x0000000140387C90
struct State_140388330;
bool sub_0000000140388330(State_140388330* pState);   // 0x0000000140388330

// Quest init (quest 36): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140388510
void sub_0000000140388510(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140387C90;
    pQuest->apfCallbacks[3] = sub_0000000140388090;
    pQuest->apfCallbacks[8] = sub_0000000140387E50;
    pQuest->apfCallbacks[0] = sub_00000001403879E0;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_00000001403875A0;
    pQuest->apfCallbacks[11] = (QuestCallback)sub_00000001403876C0;
    pQuest->apfCallbacks[13] = sub_0000000140388400;
    pQuest->apfCallbacks[14] = sub_00000001403883C0;
    pQuest->dialogChains = &g_00000001419F0AD0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_140388510();
    pQuest->nQuest = 36;
    pQuest->nSeqId = 4;
    pQuest->nQuestFilter = 33;
    pQuest->pfUnitFilter = sub_0000000140388220;
    pQuest->pfFilter = nullptr;
    pQuest->pfnCallback = sub_0000000140388330;
    pQuest->tState.n80 = 0;

}
