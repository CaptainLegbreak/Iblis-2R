extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
struct Context_140436F80;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// Eight bytes past the 32 cleared at 0x20; a double, given the original copies it through an xmm register.
struct PlayerList_140437080
{
    int aUnk[8];                            // 0x00
    double dUnk;                            // 0x20
};
struct D2QuestDataStrc
{
    char unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x20 - 0x15];
    PlayerList_140437080 tPlayers;          // 0x20
    char unk0x48[0x270 - 0x48];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;         // 0x2E8
    int nQuest;                             // 0x2F0
    bool (*pfFilter)();                     // 0x2F8
    bool (*pfUnitFilter)(void*, short, void*, Context_140436F80*);   // 0x300
};
extern QuestDialogChain g_00000001419F93E0;   // 0x00000001419F93E0
void sub_0000000140436E10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140436E10
void sub_0000000140436EE0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140436EE0
void sub_0000000140436FD0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140436FD0
bool sub_0000000140174200();   // 0x0000000140174200
bool sub_0000000140436F80(void* pGame, short nType, void* pUnit, Context_140436F80* pContext);   // 0x0000000140436F80

// Quest init: clears the event callbacks and sets three of them, the dialog chains, the two filters, the state
// bytes and the player list, and gives the quest number 16.
// 0x0000000140437080
void sub_0000000140437080(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[11] = sub_0000000140436E10;
    pQuest->apfCallbacks[0] = sub_0000000140436EE0;
    pQuest->apfCallbacks[13] = sub_0000000140436FD0;
    pQuest->dialogChains = &g_00000001419F93E0;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->nInitNo = 0;
    pQuest->tPlayers = PlayerList_140437080();
    pQuest->pfFilter = sub_0000000140174200;
    pQuest->pfUnitFilter = sub_0000000140436F80;
    pQuest->nQuest = 16;
}
