extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct D2QuestDataStrc;
struct D2QuestArgStrc;
struct QuestDialogChain;
typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

// The quest's own state at 0x20; a double at the end, given the original copies it through an xmm register.
struct QuestState_1403B94C0
{
    unsigned char b00;                      // 0x00 (0x20)
    unsigned char b01;                      // 0x01 (0x21)
    unsigned char b02;                      // 0x02 (0x22)
    unsigned char b03;                      // 0x03 (0x23)
    char aUnk04[0x18 - 0x04];
    void* p18;                              // 0x18 (0x38)
    char aUnk20[0x34 - 0x20];
    int n34;                                // 0x34 (0x54)
    char aUnk38[0x70 - 0x38];
    double d70;                             // 0x70 (0x90)
};
inline QuestState_1403B94C0 MakeState() { QuestState_1403B94C0 t; memset(&t, 0, sizeof(t)); return t; }
struct D2QuestDataStrc
{
    char unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    unsigned char nSeqId;                   // 0x15
    char unk0x16[0x20 - 0x16];
    QuestState_1403B94C0 tState;            // 0x20
    char unk0x98[0x270 - 0x98];
    QuestCallback apfCallbacks[15];         // 0x270
    QuestDialogChain* dialogChains;         // 0x2E8
    int nQuest;                             // 0x2F0
    void* pfFilter;                         // 0x2F8
    void* pfUnitFilter;                     // 0x300
    void* pfnCallback;                      // 0x308
    void Reset() { tState = QuestState_1403B94C0(); }
};
extern QuestDialogChain g_00000001419047F0;   // 0x00000001419047F0
void sub_00000001403B8F30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B8F30
void sub_00000001403B7B40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B7B40
void sub_00000001403B8420(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B8420
void sub_00000001403B0660();   // 0x00000001403B0660
struct D2QuestDataStrc_1403B7F40;
struct D2QuestArgStrc_1403B7F40;
void sub_00000001403B7F40(D2QuestDataStrc_1403B7F40* pQuestData, D2QuestArgStrc_1403B7F40* pQuestArg);   // 0x00000001403B7F40
void sub_00000001403B9400(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B9400
void sub_00000001403B93C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B93C0
void ACT2Q6_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403B8CD0
struct State;
struct Bits;
bool sub_00000001403B8360(State* pState, void* pUnused1, void* pUnused2, Bits* pBits, unsigned char* pResult);   // 0x00000001403B8360
bool sub_00000001403B91A0();   // 0x00000001403B91A0
struct Quest;
bool sub_00000001403B9310(Quest* pQuest);   // 0x00000001403B9310

// Quest init (act 2, quest 6): clears the event callbacks and sets eight of them, the dialog chains, the filters, the
// state bytes and the quest's own state, and gives the quest number 14.
// 0x00000001403B94C0
void sub_00000001403B94C0(D2QuestDataStrc* pQuest)
{
    memset(pQuest->apfCallbacks, 0, sizeof(pQuest->apfCallbacks));
    pQuest->apfCallbacks[3] = sub_00000001403B8F30;
    pQuest->apfCallbacks[0] = sub_00000001403B7B40;
    pQuest->apfCallbacks[11] = sub_00000001403B8420;
    pQuest->apfCallbacks[10] = (QuestCallback)sub_00000001403B0660;
    pQuest->apfCallbacks[2] = (QuestCallback)sub_00000001403B7F40;
    pQuest->apfCallbacks[13] = sub_00000001403B9400;
    pQuest->apfCallbacks[14] = sub_00000001403B93C0;
    pQuest->apfCallbacks[8] = ACT2Q6_Callback08_MonsterKilled;
    pQuest->dialogChains = &g_00000001419047F0;
    pQuest->bActive = 1;
    pQuest->nInitNo = 0;
    pQuest->nSeqId = 4;
    pQuest->tState = QuestState_1403B94C0();
    pQuest->pfFilter = sub_00000001403B8360;
    pQuest->pfUnitFilter = sub_00000001403B91A0;
    pQuest->pfnCallback = sub_00000001403B9310;
    pQuest->nQuest = 14;
    QuestState_1403B94C0* pState = &pQuest->tState;
    pState->b01 = 0;
    pState->b02 = 0;
    pState->b03 = 0;
    pState->p18 = nullptr;
    pState->n34 = 0;
}
