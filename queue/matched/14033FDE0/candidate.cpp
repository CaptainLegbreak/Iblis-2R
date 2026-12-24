extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14033FDE0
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
    QuestState_14033FDE0 tState;            // 0x20
    char unk0x140[0x270 - 0x140];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

struct Owner_14033EF40;
struct Event_14033EF40;
struct Quest_14033F050;
struct Quest;
struct Event;
struct State_14033DD50;
void sub_000000014033EF40(Owner_14033EF40* pOwner, Event_14033EF40* pEvent);   // 0x000000014033EF40
void ACT5Q3_Callback03_ChangedLevel(Quest_14033F050* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033F050
void sub_000000014033EC00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033EC00
void sub_000000014033DA70(Quest* quest, Event* event);   // 0x000000014033DA70
void sub_000000014033E3C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033E3C0
void sub_000000014033F660(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033F660
void sub_000000014033F970(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014033F970
void sub_000000014033FC60();   // 0x000000014033FC60
void sub_000000014033F290();   // 0x000000014033F290
bool sub_000000014033DD50(State_14033DD50* pState);   // 0x000000014033DD50
extern QuestDialogChain g_0000000141902AF0;   // 0x0000000141902AF0

// Quest init (quest 37): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014033FDE0
void sub_000000014033FDE0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014033EF40;
    pQuest->apfCallbacks[3] = (QuestCallback)ACT5Q3_Callback03_ChangedLevel;
    pQuest->apfCallbacks[0] = sub_000000014033EC00;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_000000014033DA70;
    pQuest->apfCallbacks[11] = sub_000000014033E3C0;
    pQuest->apfCallbacks[13] = sub_000000014033F660;
    pQuest->apfCallbacks[14] = sub_000000014033F970;
    pQuest->dialogChains = &g_0000000141902AF0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_14033FDE0();
    pQuest->nQuest = 37;
    pQuest->nSeqId = 5;
    pQuest->pfFilter = sub_000000014033FC60;
    pQuest->pfUnitFilter = sub_000000014033F290;
    pQuest->pfnCallback = sub_000000014033DD50;
    pQuest->tState.n80 = 0;
    pQuest->tState.n84 = 0;
    pQuest->tState.n88 = 0;
    pQuest->nQuestFilter = 34;
}
