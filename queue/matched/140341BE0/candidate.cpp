extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Args;
struct Bits;
struct D2BitBufferStrc;
struct Event;
struct Quest;
struct State;
struct State_140340EA0;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140341BE0
{
    char aUnk00[0x80 - 0x0];
    unsigned short n80;                     // 0x80
    char aUnk82[0x90 - 0x82];
    double d90;                             // 0x90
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
    QuestState_140341BE0 tState;            // 0x20
    char unk0xB8[0x270 - 0xB8];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_000000014033C540(State* state,Args* args);   // 0x000000014033C540
bool sub_0000000140340B90(D2QuestDataStrc* pQuest, void* pUnused1, void* pUnused2, D2BitBufferStrc* pFlags, unsigned char* pStatus);   // 0x0000000140340B90
void sub_0000000140340D60(Quest* quest, Event* event);   // 0x0000000140340D60
bool sub_0000000140340EA0(State_140340EA0* pState);   // 0x0000000140340EA0
void sub_0000000140340F80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140340F80
void sub_0000000140341170(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140341170
void ACT5Q4_Callback08_MonsterKilled(D2QuestDataStrc*q,D2QuestArgStrc*e);   // 0x0000000140341700
bool sub_00000001403418A0(State* state,unsigned short id,void*,Bits* bits);   // 0x00000001403418A0
void sub_0000000140341990(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140341990
void sub_0000000140341B00(Quest* quest, Event* event);   // 0x0000000140341B00
extern QuestDialogChain g_00000001419022A0;   // 0x00000001419022A0

// Quest init (quest 38): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140341BE0
void sub_0000000140341BE0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_000000014033C540;
    pQuest->apfCallbacks[3] = (QuestCallback)sub_0000000140341B00;
    pQuest->apfCallbacks[8] = ACT5Q4_Callback08_MonsterKilled;
    pQuest->apfCallbacks[0] = sub_0000000140341170;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_0000000140340D60;
    pQuest->apfCallbacks[11] = sub_0000000140340F80;
    pQuest->apfCallbacks[13] = sub_0000000140341990;
    pQuest->dialogChains = &g_00000001419022A0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->tState = QuestState_140341BE0();
    pQuest->pfFilter = sub_0000000140340B90;
    pQuest->pfUnitFilter = sub_00000001403418A0;
    pQuest->pfnCallback = sub_0000000140340EA0;
    pQuest->nQuest = 38;
    pQuest->nQuestFilter = 35;
    QuestState_140341BE0* pState = &pQuest->tState;
    pState->n80 = 0;
}
