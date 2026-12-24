extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct Ref_1403E5770;
struct State_14033B860;
struct State_1403E5770;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403E67F0
{
    char aUnk00[0x20 - 0x0];
    double d20;                             // 0x20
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
    QuestState_1403E67F0 tState;            // 0x20
    char unk0x48[0x270 - 0x48];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014033B150(Quest* quest, Event* event);   // 0x000000014033B150
bool sub_000000014033B860(State_14033B860* pState);   // 0x000000014033B860
bool sub_00000001403E5770(State_1403E5770* pState, unsigned short nSkillId, void* pUnused, Ref_1403E5770* pRef);   // 0x00000001403E5770
void ACT4Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403E5910
void sub_00000001403E5D30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403E5D30
void sub_00000001403E6410(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403E6410
void sub_00000001403E6590(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403E6590
void sub_00000001403E66F0(Quest* quest, Event* event);   // 0x00000001403E66F0
void sub_00000001403E6750(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403E6750
extern QuestDialogChain g_00000001419081C0;   // 0x00000001419081C0

// Quest init (quest 25): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403E67F0
void sub_00000001403E67F0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_00000001419081C0;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014033B150;
    pQuest->apfCallbacks[3] = sub_00000001403E6590;
    pQuest->apfCallbacks[8] = sub_00000001403E6410;
    pQuest->apfCallbacks[0] = sub_00000001403E5D30;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_00000001403E66F0;
    pQuest->apfCallbacks[11] = ACT4Q1_Callback11_ScrollMessage;
    pQuest->apfCallbacks[13] = sub_00000001403E6750;
    pQuest->bActive = 1;
    pQuest->nInitNo = 1;
    pQuest->nSeqId = 4;
    pQuest->nQuest = 25;
    pQuest->pfFilter = nullptr;
    pQuest->nQuestFilter = 24;
    pQuest->pfUnitFilter = sub_00000001403E5770;
    pQuest->tState = QuestState_1403E67F0();
    pQuest->pfnCallback = sub_000000014033B860;
}
