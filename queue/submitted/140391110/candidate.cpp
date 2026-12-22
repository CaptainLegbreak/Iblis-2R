extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct State;
struct Args;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_140391110
{
    char aUnk00[0x80 - 0x0];
    unsigned short n80;                     // 0x80
    char aUnk82[0x9C - 0x82];
    int n9C;                                // 0x9C
    char aUnkA0[0xA4 - 0xA0];
    int nA4;                                // 0xA4
    char aUnkA8[0xB0 - 0xA8];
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
    QuestState_140391110 tState;            // 0x20
    char unk0xD0[0x1A0];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

void sub_0000000140387C90(State* state, Args* args);   // 0x0000000140387C90
void sub_0000000140390C30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140390C30
void sub_00000001403906F0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403906F0
void sub_0000000140390070(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140390070
void sub_000000014038FCA0(Quest* quest, Event* event);   // 0x000000014038FCA0
void sub_000000014038FE10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014038FE10
void sub_0000000140390FD0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140390FD0
void sub_0000000140390F50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140390F50
void sub_0000000140390DA0();   // 0x0000000140390DA0
bool sub_0000000140390EC0(Quest* source);   // 0x0000000140390EC0
extern QuestDialogChain g_00000001419F2580;   // 0x00000001419F2580

// Quest init (quest 40): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x0000000140391110
void sub_0000000140391110(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140387C90;
    pQuest->apfCallbacks[3] = sub_0000000140390C30;
    pQuest->apfCallbacks[8] = sub_00000001403906F0;
    pQuest->apfCallbacks[0] = sub_0000000140390070;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_000000014038FCA0;
    pQuest->apfCallbacks[11] = sub_000000014038FE10;
    pQuest->apfCallbacks[13] = sub_0000000140390FD0;
    pQuest->apfCallbacks[14] = sub_0000000140390F50;
    pQuest->dialogChains = &g_00000001419F2580;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->tState = QuestState_140391110();
    pQuest->nQuest = 40;
    pQuest->nSeqId = 4;
    pQuest->pfFilter = nullptr;
    pQuest->nQuestFilter = 37;
    pQuest->pfUnitFilter = sub_0000000140390DA0;
    pQuest->pfnCallback = sub_0000000140390EC0;
    QuestState_140391110* pState = &pQuest->tState;
    pState->n80 = 0;
    pState->n9C = 1;
    pState->nA4 = 1;
}
