extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct State_140388330;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140439CC0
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
    QuestState_140439CC0 tState;            // 0x20
    char unk0xD0[0x270 - 0xD0];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014005F410();   // 0x000000014005F410
bool sub_0000000140388330(State_140388330* pState);   // 0x0000000140388330
bool sub_00000001404389C0(D2QuestDataStrc* pQuestData);   // 0x00000001404389C0
void sub_0000000140438D10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140438D10
void sub_00000001404390F0(Quest* quest, Event* event);   // 0x00000001404390F0
bool sub_0000000140439110(D2QuestDataStrc* pQuestData);   // 0x0000000140439110
void sub_00000001404393D0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404393D0
void sub_0000000140439640(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140439640
void sub_0000000140439930(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140439930
void sub_0000000140439A90(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140439A90
extern QuestDialogChain g_00000001419F7E70;   // 0x00000001419F7E70

// Quest init (quest 18): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140439CC0
void sub_0000000140439CC0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_00000001419F7E70;
    pQuest->pfFilter = sub_0000000140439110;
    pQuest->pfUnitFilter = sub_00000001404389C0;
    pQuest->pfnCallback = sub_0000000140388330;
    pQuest->apfCallbacks[0] = sub_0000000140438D10;
    pQuest->apfCallbacks[11] = sub_00000001404393D0;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_00000001404390F0;
    pQuest->apfCallbacks[13] = sub_0000000140439A90;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014005F410;
    pQuest->apfCallbacks[4] = sub_0000000140439640;
    pQuest->apfCallbacks[14] = sub_0000000140439930;
    pQuest->bActive = 1;
    pQuest->nState = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 0;
    pQuest->nQuest = 18;
    pQuest->nQuestFilter = 15;
    pQuest->tState = QuestState_140439CC0();
    QuestState_140439CC0* pState = &pQuest->tState;
    pState->n08 = 0;
    pState->nAC = 0;
}
