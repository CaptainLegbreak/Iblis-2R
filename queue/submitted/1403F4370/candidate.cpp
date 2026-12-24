// Actual primary a3q5.cpp ACT3Q5_Callback03_ChangedLevel; complete matched private GUID-removal body.
#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2UnitStrc{int type,classId,id;};
struct PlayerList{int playerIds[32];unsigned short playerCount;};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nMessage;                           // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nOption;                            // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x1E8-0x1D];
    PlayerList players;
    char unk26C[0x280-0x26C];
    void* pfCallback;                             // 0x280
    char unk0x288[0x2F0 - 0x288];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330
// iblis: differs takes the game's quest flag buffer
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
// Actual full matched quest GUID-removal body; private noinline exposes genuine preserved registers.
static __declspec(noinline) void sub_000000014031FB10(D2QuestDataStrc*,D2QuestArgStrc*);
// 0x000000014031FB10
static void sub_000000014031FB10(D2QuestDataStrc* quest, D2QuestArgStrc* event)
{
    if (quest->players.playerCount <= 0) return;
    int id = !event->pPlayer ? -1 : event->pPlayer->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}

void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game&&unit types, with the three-argument unit callback it calls
void sub_00000001403F4310(D2QuestDataStrc*,D2QuestArgStrc*);   // 0x00000001403F4310
// iblis: differs the same object, seen through the types this unit names
int sub_00000001403F3EA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403F3EA0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}


int sub_00000001403F4140(D2GameStrc*,D2UnitStrc*); // 0x1403F4140
// Canonical two-formal status callback; explicit iterator adapter does not invent a formal.
__forceinline int GlobalState(D2GameStrc*game){auto control=game->pQuestControl;D2_ASSERT(control->bPickedSet);return sub_0000000140281330(control->pQuestFlags,17,13);}
__forceinline void UnitIterate(D2QuestDataStrc*q,unsigned char state,bool iterate){q->nStatusFlags=0;q->nState=state;if(iterate)SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403F4140));}
// Actual full primary a3q6.cpp424 ACT3Q6 ChangedLevel, source-known only ordinary quest/stat/iterator dependencies.
// 0x1403F4370
void ACT3Q6_Callback03_ChangedLevel(D2QuestDataStrc*q,D2QuestArgStrc*e){
 const int newLevel=e->nOption;
 if(e->nMessage==75){
 sub_000000014031FB10(q,e);
 if(q->nInitNo>1&&q->nInitNo<=3){
 auto flags=sub_00000001402C4E80(e->pGame,e->pPlayer);
 const int quest=q->nQuest;D2_ASSERT(flags);
 if(QUESTRECORD_GetQuestState(flags,quest,0)==1)return;
 if(QUESTRECORD_GetQuestState(flags,quest,11)==1)return;
 if(q->nState<3)UnitIterate(q,2,false);
 if(GlobalState(e->pGame)==1)QUESTS_SetState_Inline(q,4);else QUESTS_SetState_Inline(q,5);
 SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,sub_00000001403F3EA0);
 }
 }
 if(newLevel>=98&&q->bNotIntro&&!q->nInitNo){q->nInitNo=1;q->pfCallback=reinterpret_cast<void*>(sub_00000001403F4310);}
 if(newLevel==100){
 int update=0; if(q->nState==2) {UnitIterate(q,3,true);update=1;} else if(!q->nState){UnitIterate(q,3,true);update=1;}
 if(q->nInitNo==1){if(GlobalState(e->pGame)==1)QUESTS_SetState_Inline(q,4);else QUESTS_SetState_Inline(q,5);update=1;}
 if(update)SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,sub_00000001403F3EA0);
 }else if(newLevel==102){
 if(q->nState!=4)UnitIterate(q,4,true);
 if(q->nInitNo!=4&&q->nInitNo!=5){if(GlobalState(e->pGame)==1)QUESTS_SetState_Inline(q,4);else QUESTS_SetState_Inline(q,5);}
 SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,sub_00000001403F3EA0);
 }
}
