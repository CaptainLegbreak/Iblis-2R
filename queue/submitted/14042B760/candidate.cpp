extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Holder_14042B550;
struct Quest;
struct State_14042B550;
struct Unit_14042B550;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14042B760
{
    char aUnk00[0x80 - 0x0];
    unsigned short n80;                     // 0x80
    char aUnk82[0x104 - 0x82];
    unsigned short n104;                    // 0x104
    char aUnk106[0x188 - 0x106];
    unsigned short n188;                    // 0x188
    char aUnk18A[0x18C - 0x18A];
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    unsigned short n194;                    // 0x194
    char aUnk196[0x198 - 0x196];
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
    QuestState_14042B760 tState;            // 0x20
    char unk0x1B8[0x270 - 0x1B8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014042A140(Quest* quest, Event* event);   // 0x000000014042A140
void sub_000000014042A260(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042A260
void sub_000000014042A5A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042A5A0
void ACT1Q6_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042A7A0
void sub_000000014042B1D0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042B1D0
bool sub_000000014042B550(State_14042B550* pState, short nSkill, Unit_14042B550* pUnit, Holder_14042B550* pHolder);   // 0x000000014042B550
bool sub_000000014042B690(Quest* quest);   // 0x000000014042B690
void sub_000000014042B6C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014042B6C0
extern QuestDialogChain g_00000001419F5260;   // 0x00000001419F5260

// Quest init (quest 6): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x000000014042B760
void sub_000000014042B760(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[3] = ACT1Q6_Callback03_ChangedLevel;
    pQuest->apfCallbacks[8] = sub_000000014042B1D0;
    pQuest->apfCallbacks[0] = sub_000000014042A5A0;
    pQuest->apfCallbacks[11] = sub_000000014042A260;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_000000014042A140;
    pQuest->apfCallbacks[13] = sub_000000014042B6C0;
    pQuest->pfnCallback = sub_000000014042B690;
    pQuest->dialogChains = &g_00000001419F5260;
    pQuest->nQuest = 6;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_14042B760();
    pQuest->nSeqId = 4;
    pQuest->nQuestFilter = 37;
    pQuest->pfFilter = nullptr;
    pQuest->pfUnitFilter = sub_000000014042B550;
    QuestState_14042B760* pState = &pQuest->tState;
    pState->n18C = 0;
    pState->n190 = 0;
    pState->n194 = 0;
    pState->n80 = 0;
    pState->n104 = 0;
    pState->n188 = 0;
}
