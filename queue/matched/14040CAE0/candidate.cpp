extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Quest;
struct Event;
struct State;
struct Bits;
struct State_140387020;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_14040CAE0
{
    char aUnk00[0x08 - 0x00];
    int n08;                                // 0x08
    char aUnk0C[0x98 - 0x0C];
    unsigned short n98;                     // 0x98
    char aUnk9A[0xA8 - 0x9A];
};
inline QuestState_14040CAE0 MakeState_14040CAE0() { QuestState_14040CAE0 t; memset(&t, 0, sizeof(t)); return t; }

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
    QuestState_14040CAE0 tState;            // 0x20
    char unk0xC8[0x270 - 0xC8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;         // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014040C5A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040C5A0
void sub_000000014040BD50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040BD50
void ACT2Q3_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040C750
void sub_000000014040C000(Quest* quest, Event* event);   // 0x000000014040C000
void sub_000000014040C920(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014040C920
bool sub_000000014040C490(State* state, unsigned short id, void*, Bits* bits);   // 0x000000014040C490
bool sub_0000000140387020(State_140387020* pState);   // 0x0000000140387020
extern QuestDialogChain g_00000001419F3050;   // 0x00000001419F3050

// Quest init (act 2, quest 3): clears the event callbacks and sets five of them, the dialog chains, the filters, the
// state bytes and the quest's own state, and gives the quest number 11.
// 0x000000014040CAE0
void sub_000000014040CAE0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[0] = sub_000000014040C5A0;
    pQuest->apfCallbacks[11] = sub_000000014040BD50;
    pQuest->apfCallbacks[3] = ACT2Q3_Callback03_ChangedLevel;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014040C000;
    pQuest->apfCallbacks[13] = sub_000000014040C920;
    pQuest->dialogChains = &g_00000001419F3050;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = MakeState_14040CAE0();
    pQuest->nQuest = 11;
    pQuest->nSeqId = 4;
    pQuest->pfFilter = nullptr;
    pQuest->nQuestFilter = 11;
    pQuest->pfUnitFilter = sub_000000014040C490;
    pQuest->pfnCallback = sub_0000000140387020;
    QuestState_14040CAE0* pState = &pQuest->tState;
    pState->n08 = 0;
    pState->n98 = 0;
}
