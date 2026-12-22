extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct D2BitBufferStrc;
struct Event;
struct Quest;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140422340
{
    int n00;                                // 0x00
    char aUnk04[0x8 - 0x4];
    int n08;                                // 0x08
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
    QuestState_140422340 tState;            // 0x20
    char unk0x2C[0x270 - 0x2C];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140386970(Quest* quest, Event* event);   // 0x0000000140386970
void sub_00000001404216C0(Quest* quest, Event* event);   // 0x00000001404216C0
void sub_0000000140421740(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140421740
void sub_0000000140421980(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140421980
void ACT1Q2_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e);   // 0x0000000140421EC0
void sub_0000000140422040(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140422040
bool sub_0000000140422160(D2QuestDataStrc* pQuest, short nClass, void* pUnused, D2BitBufferStrc* pFlags);   // 0x0000000140422160
bool sub_0000000140422200(Quest* pQuestData);   // 0x0000000140422200
void sub_00000001404222A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404222A0
extern QuestDialogChain g_00000001419F4D90;   // 0x00000001419F4D90

// Quest init (quest 2): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140422340
void sub_0000000140422340(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[3] = sub_0000000140422040;
    pQuest->apfCallbacks[8] = ACT1Q2_Callback08_MonsterKilled;
    pQuest->apfCallbacks[0] = sub_0000000140421980;
    pQuest->apfCallbacks[11] = sub_0000000140421740;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140386970;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_00000001404216C0;
    pQuest->apfCallbacks[13] = sub_00000001404222A0;
    pQuest->pfnCallback = sub_0000000140422200;
    pQuest->dialogChains = &g_00000001419F4D90;
    pQuest->nQuest = 2;
    pQuest->bActive = 1;
    pQuest->tState = QuestState_140422340();
    QuestState_140422340* pState = &pQuest->tState;
    pState->n00 = 0;
    pQuest->pfFilter = nullptr;
    pQuest->nSeqId = 4;
    pQuest->nQuestFilter = 4;
    pQuest->pfUnitFilter = sub_0000000140422160;
    pState->n08 = 0;
    pQuest->nInitNo = 0;
}
