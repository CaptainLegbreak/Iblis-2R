extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Quest;
struct Event;
struct State;
struct Bits;
struct State_14033B860;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403B43D0
{
    char aUnk00[0x08 - 0x00];
    int n08;                                // 0x08
    char aUnk0C[0x98 - 0x0C];
    unsigned short n98;                     // 0x98
    char aUnk9A[0xA8 - 0x9A];
};
inline QuestState_1403B43D0 MakeState_1403B43D0() { QuestState_1403B43D0 t; memset(&t, 0, sizeof(t)); return t; }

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
    QuestState_1403B43D0 tState;            // 0x20
    char unk0xC8[0x270 - 0xC8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;         // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001403B3E10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B3E10
void sub_00000001403B3550(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B3550
void ACT2Q3_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B4000
void sub_00000001403B3870(Quest* quest, Event* event);   // 0x00000001403B3870
void sub_00000001403B4210(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B4210
bool sub_00000001403B3D00(State* state, unsigned short id, void*, Bits* bits);   // 0x00000001403B3D00
bool sub_000000014033B860(State_14033B860* pState);   // 0x000000014033B860
extern QuestDialogChain g_0000000141903E50;   // 0x0000000141903E50

// Quest init (act 2, quest 3): clears the event callbacks and sets five of them, the dialog chains, the filters, the
// state bytes and the quest's own state, and gives the quest number 11.
// 0x00000001403B43D0
void sub_00000001403B43D0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[0] = sub_00000001403B3E10;
    pQuest->apfCallbacks[11] = sub_00000001403B3550;
    pQuest->apfCallbacks[3] = ACT2Q3_Callback03_ChangedLevel;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403B3870;
    pQuest->apfCallbacks[13] = sub_00000001403B4210;
    pQuest->dialogChains = &g_0000000141903E50;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = MakeState_1403B43D0();
    pQuest->nQuest = 11;
    pQuest->nSeqId = 4;
    pQuest->pfFilter = nullptr;
    pQuest->nQuestFilter = 11;
    pQuest->pfUnitFilter = sub_00000001403B3D00;
    pQuest->pfnCallback = sub_000000014033B860;
    QuestState_1403B43D0* pState = &pQuest->tState;
    pState->n08 = 0;
    pState->n98 = 0;
}
