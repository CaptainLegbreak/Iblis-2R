extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Quest;
struct QuestEvent;
struct State;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403F1D10
{
    char aUnk00[0x1 - 0x0];
    unsigned char n01;                      // 0x01
    char aUnk02[0xC - 0x2];
    unsigned char n0C;                      // 0x0C
    char aUnk0D[0x18 - 0xD];
    int n18;                                // 0x18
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
    QuestState_1403F1D10 tState;            // 0x20
    char unk0x3C[0x268 - 0x3C];
    unsigned short n268;                    // 0x268
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001403B0660();   // 0x00000001403B0660
bool sub_00000001403F0860(D2QuestDataStrc* pQuestData);   // 0x00000001403F0860
void sub_00000001403F0A50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F0A50
void sub_00000001403F0C80(Quest* quest, QuestEvent* event);   // 0x00000001403F0C80
bool sub_00000001403F0D80(D2QuestDataStrc* pQuestData);   // 0x00000001403F0D80
void ACT3Q4_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F0F80
void ACT3Q4_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F14A0
bool sub_00000001403F1670(State* state);   // 0x00000001403F1670
void sub_00000001403F1760(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F1760
void sub_00000001403F1A70(Quest* quest);   // 0x00000001403F1A70
void sub_00000001403F1AB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F1AB0
extern QuestDialogChain g_0000000141909D20;   // 0x0000000141909D20

// Quest init (quest 20): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403F1D10
void sub_00000001403F1D10(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_0000000141909D20;
    pQuest->pfUnitFilter = sub_00000001403F0860;
    pQuest->pfFilter = sub_00000001403F0D80;
    pQuest->pfnCallback = sub_00000001403F1670;
    pQuest->apfCallbacks[4] = ACT3Q4_Callback04_ItemPickedUp;
    pQuest->apfCallbacks[0] = sub_00000001403F0A50;
    pQuest->apfCallbacks[11] = ACT3Q4_Callback11_ScrollMessage;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_00000001403F0C80;
    pQuest->apfCallbacks[13] = sub_00000001403F1760;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403B0660;
    pQuest->apfCallbacks[14] = sub_00000001403F1AB0;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_00000001403F1A70;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 0;
    pQuest->nQuest = 20;
    pQuest->nQuestFilter = 16;
    QuestState_1403F1D10* pState = &pQuest->tState;
    pState->n18 = 0;
    pQuest->n268 = 0;
    pQuest->tState = QuestState_1403F1D10();
    pState->n0C = 1;
    pState->n01 = 1;
}
