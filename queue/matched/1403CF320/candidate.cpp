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
struct QuestState_1403CF320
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
    QuestState_1403CF320 tState;            // 0x20
    char unk0x1E8[0x270 - 0x1E8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001403CB940(Quest* quest, QuestEvent* event);   // 0x00000001403CB940
void ACT1Q4_Callback11_ScrollMessage();   // 0x00000001403CBA20
void sub_00000001403CC070(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403CC070
void sub_00000001403CCA70(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403CCA70
void sub_00000001403CCD30(Quest* quest, Event* event);   // 0x00000001403CCD30
void sub_00000001403CCDE0(State* state,Args* args);   // 0x00000001403CCDE0
void sub_00000001403CCED0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403CCED0
void ACT1Q4_Callback04_ItemPickedUp(Quest* quest, void* event);   // 0x00000001403CD480
void ACT1Q4_Callback06_ResetInifussTree(Quest* quest);   // 0x00000001403CD4C0
bool sub_00000001403CD6B0(D2QuestDataStrc* pQuestData);   // 0x00000001403CD6B0
bool sub_00000001403CEC70(D2QuestDataStrc* pQuest);   // 0x00000001403CEC70
void sub_00000001403CED60(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403CED60
void sub_00000001403CF180(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403CF180
extern QuestDialogChain g_00000001419063A0;   // 0x00000001419063A0

// Quest init (quest 4): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403CF320
void sub_00000001403CF320(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->nQuest = 4;
    pQuest->apfCallbacks[3] = sub_00000001403CCED0;
    pQuest->apfCallbacks[4] = (QuestCallback)ACT1Q4_Callback04_ItemPickedUp;
    pQuest->apfCallbacks[6] = (QuestCallback)ACT1Q4_Callback06_ResetInifussTree;
    pQuest->apfCallbacks[14] = sub_00000001403CCA70;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_00000001403CCD30;
    pQuest->apfCallbacks[8] = sub_00000001403CF180;
    pQuest->dialogChains = &g_00000001419063A0;
    pQuest->pfUnitFilter = sub_00000001403CD6B0;
    pQuest->apfCallbacks[0] = sub_00000001403CC070;
    pQuest->apfCallbacks[11] = (QuestCallback)ACT1Q4_Callback11_ScrollMessage;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403CCDE0;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_00000001403CB940;
    pQuest->apfCallbacks[13] = sub_00000001403CED60;
    pQuest->pfnCallback = sub_00000001403CEC70;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->pfFilter = nullptr;
    pQuest->nSeqId = 6;
    pQuest->nQuestFilter = 3;
    pQuest->tState = QuestState_1403CF320();
    QuestState_1403CF320* pState = &pQuest->tState;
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
