extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
struct Context_1403EB2F0;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// Eight bytes past the 32 cleared at 0x20; a double, given the original copies it through an xmm register.
struct PlayerList_1403EB3F0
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
    PlayerList_1403EB3F0 tPlayers;          // 0x20
    char unk0x48[0x270 - 0x48];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;         // 0x2E8
    int nQuest;                             // 0x2F0
    bool (*pfFilter)();                     // 0x2F8
    bool (*pfUnitFilter)(void*, short, void*, Context_1403EB2F0*);   // 0x300
};
extern QuestDialogChain g_000000014190A1F0;   // 0x000000014190A1F0
void sub_00000001403EB180(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EB180
void sub_00000001403EB250(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EB250
void sub_00000001403EB340(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403EB340
bool sub_00000001401455C0();   // 0x00000001401455C0
bool sub_00000001403EB2F0(void* pGame, short nType, void* pUnit, Context_1403EB2F0* pContext);   // 0x00000001403EB2F0

// Quest init: clears the event callbacks and sets three of them, the dialog chains, the two filters, the state
// bytes and the player list, and gives the quest number 16.
// 0x00000001403EB3F0
void sub_00000001403EB3F0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[11] = sub_00000001403EB180;
    pQuest->apfCallbacks[0] = sub_00000001403EB250;
    pQuest->apfCallbacks[13] = sub_00000001403EB340;
    pQuest->dialogChains = &g_000000014190A1F0;
    pQuest->bActive = 1;
    pQuest->nState = 0;
    pQuest->nInitNo = 0;
    pQuest->tPlayers = PlayerList_1403EB3F0();
    pQuest->pfFilter = sub_00000001401455C0;
    pQuest->pfUnitFilter = sub_00000001403EB2F0;
    pQuest->nQuest = 16;
}
