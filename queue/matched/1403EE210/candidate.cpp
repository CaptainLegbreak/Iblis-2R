extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct State_14033CC50;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403EE210
{
    char aUnk00[0x8 - 0x0];
    int n08;                                // 0x08
    char aUnk0C[0xAC - 0xC];
    unsigned short nAC;                     // 0xAC
    char aUnkAE[0xB0 - 0xAE];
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
    QuestState_1403EE210 tState;            // 0x20
    char unk0xD0[0x270 - 0xD0];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140063C80();   // 0x0000000140063C80
bool sub_000000014033CC50(State_14033CC50* pState);   // 0x000000014033CC50
bool sub_00000001403ECE80(D2QuestDataStrc* pQuestData);   // 0x00000001403ECE80
void sub_00000001403ED1D0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403ED1D0
void sub_00000001403ED5B0(Quest* quest, Event* event);   // 0x00000001403ED5B0
bool sub_00000001403ED630(D2QuestDataStrc* pQuestData);   // 0x00000001403ED630
void sub_00000001403ED8F0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403ED8F0
void sub_00000001403EDB90(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EDB90
void sub_00000001403EDE80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EDE80
void sub_00000001403EDFE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EDFE0
extern QuestDialogChain g_0000000141908C70;   // 0x0000000141908C70

// Quest init (quest 18): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403EE210
void sub_00000001403EE210(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_0000000141908C70;
    pQuest->pfFilter = sub_00000001403ED630;
    pQuest->pfUnitFilter = sub_00000001403ECE80;
    pQuest->pfnCallback = sub_000000014033CC50;
    pQuest->apfCallbacks[0] = sub_00000001403ED1D0;
    pQuest->apfCallbacks[11] = sub_00000001403ED8F0;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_00000001403ED5B0;
    pQuest->apfCallbacks[13] = sub_00000001403EDFE0;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140063C80;
    pQuest->apfCallbacks[4] = sub_00000001403EDB90;
    pQuest->apfCallbacks[14] = sub_00000001403EDE80;
    pQuest->bActive = 1;
    pQuest->nState = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 0;
    pQuest->nQuest = 18;
    pQuest->nQuestFilter = 15;
    pQuest->tState = QuestState_1403EE210();
    QuestState_1403EE210* pState = &pQuest->tState;
    pState->n08 = 0;
    pState->nAC = 0;
}
