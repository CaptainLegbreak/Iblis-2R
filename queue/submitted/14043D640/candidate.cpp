extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Quest;
struct QuestEvent;
struct State;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14043D640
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
    QuestState_14043D640 tState;            // 0x20
    char unk0x3C[0x268 - 0x3C];
    unsigned short n268;                    // 0x268
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140408F50();   // 0x0000000140408F50
bool sub_000000014043C260(D2QuestDataStrc* pQuestData);   // 0x000000014043C260
void sub_000000014043C450(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014043C450
void sub_000000014043C680(Quest* quest, QuestEvent* event);   // 0x000000014043C680
bool sub_000000014043C780(D2QuestDataStrc* pQuestData);   // 0x000000014043C780
void ACT3Q4_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014043C980
void ACT3Q4_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014043CE10
bool sub_000000014043CFA0(State* state);   // 0x000000014043CFA0
void sub_000000014043D090(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014043D090
void sub_000000014043D3A0(Quest* quest);   // 0x000000014043D3A0
void sub_000000014043D3E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014043D3E0
extern QuestDialogChain g_00000001419F8F20;   // 0x00000001419F8F20

// Quest init (quest 20): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014043D640
void sub_000000014043D640(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->dialogChains = &g_00000001419F8F20;
    pQuest->pfUnitFilter = sub_000000014043C260;
    pQuest->pfFilter = sub_000000014043C780;
    pQuest->pfnCallback = sub_000000014043CFA0;
    pQuest->apfCallbacks[4] = ACT3Q4_Callback04_ItemPickedUp;
    pQuest->apfCallbacks[0] = sub_000000014043C450;
    pQuest->apfCallbacks[11] = ACT3Q4_Callback11_ScrollMessage;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_000000014043C680;
    pQuest->apfCallbacks[13] = sub_000000014043D090;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140408F50;
    pQuest->apfCallbacks[14] = sub_000000014043D3E0;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_000000014043D3A0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 0;
    pQuest->nQuest = 20;
    pQuest->nQuestFilter = 16;
    QuestState_14043D640* pState = &pQuest->tState;
    pState->n18 = 0;
    pQuest->n268 = 0;
    pQuest->tState = QuestState_14043D640();
    pState->n0C = 1;
    pState->n01 = 1;
}
