extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Args;
struct Event;
struct Quest;
struct QuestEvent;
struct State;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1404273D0
{
    char aUnk00[0xC - 0x0];
    unsigned short n0C;                     // 0x0C
    char aUnk0E[0x28 - 0xE];
    int n28;                                // 0x28
    unsigned short n2C;                     // 0x2C
    char aUnk2E[0x30 - 0x2E];
    int n30;                                // 0x30
    char aUnk34[0x38 - 0x34];
    int n38;                                // 0x38
    char aUnk3C[0x46 - 0x3C];
    unsigned short n46;                     // 0x46
    char aUnk48[0x49 - 0x48];
    unsigned char n49;                      // 0x49
    unsigned short n4A;                     // 0x4A
    char aUnk4C[0x4E - 0x4C];
    unsigned char n4E;                      // 0x4E
    char aUnk4F[0x50 - 0x4F];
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    char aUnk64[0x65 - 0x64];
    unsigned char n65;                      // 0x65
    char aUnk66[0x140 - 0x66];
    unsigned short n140;                    // 0x140
    char aUnk142[0x1C4 - 0x142];
    unsigned short n1C4;                    // 0x1C4
    char aUnk1C6[0x1C8 - 0x1C6];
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
    QuestState_1404273D0 tState;            // 0x20
    char unk0x1E8[0x270 - 0x1E8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140423BA0(Quest* quest, QuestEvent* event);   // 0x0000000140423BA0
void ACT1Q4_Callback11_ScrollMessage();   // 0x0000000140423C80
void sub_0000000140424280(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140424280
void sub_0000000140424C80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140424C80
void sub_0000000140424EF0(Quest* quest, Event* event);   // 0x0000000140424EF0
void sub_0000000140424F60(State* state,Args* args);   // 0x0000000140424F60
void sub_0000000140425050(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140425050
void ACT1Q4_Callback04_ItemPickedUp(Quest* quest, void* event);   // 0x00000001404255B0
void ACT1Q4_Callback06_ResetInifussTree(Quest* quest);   // 0x0000000140425610
bool sub_00000001404257F0(D2QuestDataStrc* pQuestData);   // 0x00000001404257F0
bool sub_0000000140426D50(D2QuestDataStrc* pQuest);   // 0x0000000140426D50
void sub_0000000140426E10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140426E10
void sub_0000000140427230(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140427230
extern QuestDialogChain g_00000001419F55A0;   // 0x00000001419F55A0

// Quest init (quest 4): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001404273D0
void sub_00000001404273D0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->nQuest = 4;
    pQuest->apfCallbacks[3] = sub_0000000140425050;
    pQuest->apfCallbacks[4] = (QuestCallback)ACT1Q4_Callback04_ItemPickedUp;
    pQuest->apfCallbacks[6] = (QuestCallback)ACT1Q4_Callback06_ResetInifussTree;
    pQuest->apfCallbacks[14] = sub_0000000140424C80;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_0000000140424EF0;
    pQuest->apfCallbacks[8] = sub_0000000140427230;
    pQuest->dialogChains = &g_00000001419F55A0;
    pQuest->pfUnitFilter = sub_00000001404257F0;
    pQuest->apfCallbacks[0] = sub_0000000140424280;
    pQuest->apfCallbacks[11] = (QuestCallback)ACT1Q4_Callback11_ScrollMessage;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140424F60;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_0000000140423BA0;
    pQuest->apfCallbacks[13] = sub_0000000140426E10;
    pQuest->pfnCallback = sub_0000000140426D50;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->pfFilter = nullptr;
    pQuest->nSeqId = 6;
    pQuest->nQuestFilter = 3;
    pQuest->tState = QuestState_1404273D0();
    QuestState_1404273D0* pState = &pQuest->tState;
    pState->n0C = 0;
    pState->n4A = 0;
    pState->n4E = 0;
    pState->n2C = 0;
    pState->n28 = 0;
    pState->n49 = 0;
    pState->n30 = 0;
    pState->n38 = 0;
    pState->n46 = 0;
    pState->n54 = 0;
    pState->n58 = 0;
    pState->n5C = 0;
    pState->n60 = 0;
    pState->n50 = 0;
    pState->n65 = 0;
    pState->n140 = 0;
    pState->n1C4 = 0;
}
