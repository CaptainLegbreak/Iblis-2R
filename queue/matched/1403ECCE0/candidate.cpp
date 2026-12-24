extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Arg;
struct D2BitBufferStrc;
struct D2UnitStrc;
struct Event;
struct Quest;
struct QuestEvent;
struct QuestFlags_1403EB860;
struct Quest_1403EB860;
struct State_14033B860;
struct Unit;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403ECCE0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
    char aUnk03[0x9C - 0x3];
    unsigned short n9C;                     // 0x9C
    char aUnk9E[0xA0 - 0x9E];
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
    QuestState_1403ECCE0 tState;            // 0x20
    char unk0xC0[0x270 - 0xC0];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

bool sub_000000014033B860(State_14033B860* pState);   // 0x000000014033B860
void sub_00000001403B0660();   // 0x00000001403B0660
bool sub_00000001403EB860(Quest_1403EB860* pQuest, unsigned short nEvent, Unit* pPlayer, QuestFlags_1403EB860** ppFlags);   // 0x00000001403EB860
void sub_00000001403EBA10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EBA10
void sub_00000001403EBDB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EBDB0
void ACT3Q1_Callback11_ScrollMessage(Quest* q,Arg* arg);   // 0x00000001403EBF80
void ACT3Q1_Callback04_ItemPickedUp(Quest* quest, QuestEvent* event);   // 0x00000001403EC2A0
void sub_00000001403EC390(Quest* quest, Event* event);   // 0x00000001403EC390
void sub_00000001403EC6A0(Quest* quest);   // 0x00000001403EC6A0
void sub_00000001403EC6E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EC6E0
void sub_00000001403EC820(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EC820
bool ACT3Q1_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus);   // 0x00000001403ECB20
extern QuestDialogChain g_0000000141908950;   // 0x0000000141908950

// Quest init (quest 17): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403ECCE0
void sub_00000001403ECCE0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_0000000141908950;
    pQuest->pfFilter = ACT3Q1_StatusFilterCallback;
    pQuest->pfUnitFilter = sub_00000001403EB860;
    pQuest->pfnCallback = sub_000000014033B860;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->nQuest = 17;
    pQuest->nQuestFilter = 19;
    pQuest->tState = QuestState_1403ECCE0();
    pQuest->apfCallbacks[4] = (QuestCallback)ACT3Q1_Callback04_ItemPickedUp;
    pQuest->apfCallbacks[5] = (QuestCallback)sub_00000001403EC390;
    pQuest->apfCallbacks[0] = sub_00000001403EBA10;
    pQuest->apfCallbacks[11] = (QuestCallback)ACT3Q1_Callback11_ScrollMessage;
    pQuest->apfCallbacks[3] = sub_00000001403EBDB0;
    pQuest->apfCallbacks[13] = sub_00000001403EC820;
    pQuest->apfCallbacks[14] = sub_00000001403EC6E0;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403B0660;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_00000001403EC6A0;
    QuestState_1403ECCE0* pState = &pQuest->tState;
    pState->n01 = 0; pState->n9C = 0; pState->n02 = 0; pState->n00 = 1;
}
