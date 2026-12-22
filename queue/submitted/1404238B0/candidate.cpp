extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Event;
struct Quest;
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state, at 0x20 of the quest.
struct QuestState_1404238B0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned short n02;                     // 0x02
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
    char aUnk09[0x10 - 0x9];
    unsigned char n10;                      // 0x10
    char aUnk11[0x12 - 0x11];
    unsigned short n12;                     // 0x12
    char aUnk14[0x94 - 0x14];
    unsigned short n94;                     // 0x94
    char aUnk96[0x98 - 0x96];
    int n98;                                // 0x98
    int aUnk9C[(0xA4 - 0x9C) / 4];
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
    QuestState_1404238B0 tState;            // 0x20
    char unk0xC4[0x270 - 0xC4];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;        // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
};

bool sub_0000000140422200(Quest* pQuestData);   // 0x0000000140422200
void sub_0000000140422580(Quest* quest, Event* event);   // 0x0000000140422580
void sub_00000001404226C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404226C0
void sub_00000001404229A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404229A0
void sub_0000000140422BE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140422BE0
void sub_0000000140422CE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140422CE0
void sub_0000000140422DB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140422DB0
void sub_0000000140422EF0(Quest* quest);   // 0x0000000140422EF0
void sub_0000000140422F40(Quest* quest, Event* event);   // 0x0000000140422F40
void ACT1Q3_ResetMalus(D2QuestDataStrc*q);   // 0x0000000140422FA0
bool sub_0000000140423350(D2QuestDataStrc* pQuestData);   // 0x0000000140423350
bool sub_00000001404234B0(D2QuestDataStrc* pQuestData);   // 0x00000001404234B0
void sub_00000001404236B0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404236B0
extern QuestDialogChain g_00000001419F6230;   // 0x00000001419F6230

// Quest init (quest 3): clears the event callbacks and sets the ones it uses, then the dialog chains, the filters and
// the quest's own state.
// 0x00000001404238B0
void sub_00000001404238B0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->bActive = 1;
    pQuest->apfCallbacks[3] = sub_0000000140422BE0;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_0000000140422F40;
    pQuest->apfCallbacks[9] = (QuestCallback)sub_0000000140422EF0;
    pQuest->apfCallbacks[14] = sub_0000000140422DB0;
    pQuest->apfCallbacks[4] = sub_0000000140422CE0;
    pQuest->apfCallbacks[6] = (QuestCallback)ACT1Q3_ResetMalus;
    pQuest->apfCallbacks[0] = sub_00000001404229A0;
    pQuest->apfCallbacks[11] = sub_00000001404226C0;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_0000000140422580;
    pQuest->apfCallbacks[13] = sub_00000001404236B0;
    pQuest->pfnCallback = sub_0000000140422200;
    pQuest->dialogChains = &g_00000001419F6230;
    pQuest->nQuest = 3;
    pQuest->tState = QuestState_1404238B0();
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 5;
    pQuest->nQuestFilter = 6;
    pQuest->pfFilter = sub_00000001404234B0;
    pQuest->pfUnitFilter = sub_0000000140423350;
    QuestState_1404238B0* pState = &pQuest->tState;
    pState->n00 = 0;
    pState->n01 = 0;
    pState->n02 = 0;
    pState->n04 = 0;
    pState->n10 = 0;
    pState->n12 = 0;
    pState->n08 = 0;
    pState->n98 = 0;
    pState->n94 = 0;
}
