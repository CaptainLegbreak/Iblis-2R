extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14038B3D0
{
    char aUnk00[0x80];
    unsigned short n80;                     // 0x80
    char aUnk82[0x02];
    int n84;                                // 0x84
    int n88;                                // 0x88
    char aUnk8C[0x120 - 0x8C];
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
    QuestState_14038B3D0 tState;            // 0x20
    char unk0x140[0x270 - 0x140];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

struct Owner_14038A590;
struct Event_14038A590;
struct Quest_14038A6A0;
struct Quest;
struct Event;
struct State_1403893F0;
void sub_000000014038A590(Owner_14038A590* pOwner, Event_14038A590* pEvent);   // 0x000000014038A590
void ACT5Q3_Callback03_ChangedLevel(Quest_14038A6A0* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038A6A0
void sub_000000014038A250(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038A250
void sub_0000000140389110(Quest* quest, Event* event);   // 0x0000000140389110
void sub_0000000140389A60(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140389A60
void sub_000000014038AC50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038AC50
void sub_000000014038AF60(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038AF60
void sub_000000014038B250();   // 0x000000014038B250
void sub_000000014038A880();   // 0x000000014038A880
bool sub_00000001403893F0(State_1403893F0* pState);   // 0x00000001403893F0
extern QuestDialogChain g_00000001419F1B60;   // 0x00000001419F1B60

// Quest init (quest 37): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014038B3D0
void sub_000000014038B3D0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014038A590;
    pQuest->apfCallbacks[3] = (QuestCallback)ACT5Q3_Callback03_ChangedLevel;
    pQuest->apfCallbacks[0] = sub_000000014038A250;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_0000000140389110;
    pQuest->apfCallbacks[11] = sub_0000000140389A60;
    pQuest->apfCallbacks[13] = sub_000000014038AC50;
    pQuest->apfCallbacks[14] = sub_000000014038AF60;
    pQuest->dialogChains = &g_00000001419F1B60;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_14038B3D0();
    pQuest->nQuest = 37;
    pQuest->nSeqId = 5;
    pQuest->pfFilter = sub_000000014038B250;
    pQuest->pfUnitFilter = sub_000000014038A880;
    pQuest->pfnCallback = sub_00000001403893F0;
    pQuest->tState.n80 = 0;
    pQuest->tState.n84 = 0;
    pQuest->tState.n88 = 0;
    pQuest->nQuestFilter = 34;
}
