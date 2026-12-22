extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct Ref_1404317B0;
struct State_140387020;
struct State_1404317B0;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140432770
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
    QuestState_140432770 tState;            // 0x20
    char unk0x48[0x270 - 0x48];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140386970(Quest* quest, Event* event);   // 0x0000000140386970
bool sub_0000000140387020(State_140387020* pState);   // 0x0000000140387020
bool sub_00000001404317B0(State_1404317B0* pState, unsigned short nSkillId, void* pUnused, Ref_1404317B0* pRef);   // 0x00000001404317B0
void ACT4Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140431950
void sub_0000000140431D20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140431D20
void sub_0000000140432400(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140432400
void sub_0000000140432550(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140432550
void sub_0000000140432670(Quest* quest, Event* event);   // 0x0000000140432670
void sub_00000001404326D0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404326D0
extern QuestDialogChain g_00000001419F73C0;   // 0x00000001419F73C0

// Quest init (quest 25): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140432770
void sub_0000000140432770(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_00000001419F73C0;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140386970;
    pQuest->apfCallbacks[3] = sub_0000000140432550;
    pQuest->apfCallbacks[8] = sub_0000000140432400;
    pQuest->apfCallbacks[0] = sub_0000000140431D20;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_0000000140432670;
    pQuest->apfCallbacks[11] = ACT4Q1_Callback11_ScrollMessage;
    pQuest->apfCallbacks[13] = sub_00000001404326D0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 1;
    pQuest->nSeqId = 4;
    pQuest->nQuest = 25;
    pQuest->pfFilter = nullptr;
    pQuest->nQuestFilter = 24;
    pQuest->pfUnitFilter = sub_00000001404317B0;
    pQuest->tState = QuestState_140432770();
    pQuest->pfnCallback = sub_0000000140387020;
}
