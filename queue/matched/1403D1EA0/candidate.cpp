extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Args;
struct Quest;
struct QuestNpcFilter;
struct State;
struct Unit;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1403D1EA0
{
    char aUnk00[0x10C - 0x0];
    unsigned short n10C;                    // 0x10C
    char aUnk10E[0x118 - 0x10E];
    double d118;                            // 0x118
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
    QuestState_1403D1EA0 tState;            // 0x20
    char unk0x140[0x270 - 0x140];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_00000001403D0870(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D0870
void sub_00000001403D0B00(State* state,Args* args);   // 0x00000001403D0B00
void sub_00000001403D0C10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D0C10
void sub_00000001403D11B0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D11B0
bool sub_00000001403D13D0(Quest* pQuestData);   // 0x00000001403D13D0
bool sub_00000001403D1470(QuestNpcFilter* quest, short npc, Unit* player);   // 0x00000001403D1470
void sub_00000001403D19E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D19E0
void sub_00000001403D1DF0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403D1DF0
extern QuestDialogChain g_0000000141906950;   // 0x0000000141906950

// Quest init (quest 5): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001403D1EA0
void sub_00000001403D1EA0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[3] = sub_00000001403D11B0;
    pQuest->apfCallbacks[11] = sub_00000001403D0870;
    pQuest->apfCallbacks[0] = sub_00000001403D0C10;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403D0B00;
    pQuest->apfCallbacks[8] = sub_00000001403D19E0;
    pQuest->apfCallbacks[13] = sub_00000001403D1DF0;
    pQuest->dialogChains = &g_0000000141906950;
    pQuest->pfUnitFilter = sub_00000001403D1470;
    pQuest->pfnCallback = sub_00000001403D13D0;
    pQuest->nQuest = 5;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->pfFilter = nullptr;
    pQuest->tState = QuestState_1403D1EA0();
    pQuest->nQuestFilter = 3;
    QuestState_1403D1EA0* pState = &pQuest->tState;
    pState->n10C = 0;
}
