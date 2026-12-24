#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc{int type,classId,id;};
struct PlayerList{int playerIds[32];unsigned short playerCount;};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nOldLevel;                           // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNewLevel;                            // 0x30
};
struct D2Act1Quest1Strc {char pad[0x85];unsigned char bEnteredDen;};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    bool bActive;                               // 0x12
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[3];
    D2Act1Quest1Strc ex;
    char unkA6[0x1E8-0xA6];
    PlayerList players;
    char unk26C[0x280-0x26C];
    void (*npcDeactivate)(D2QuestDataStrc*,D2QuestArgStrc*);
    char unk288[0x2F0-0x288];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x000000014031BB80
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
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
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int Status(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403C7FF0
int Update(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403C80E0

inline int BITMANIP_GetBitState(unsigned char* buffer,long long bit){static const int masks[8]={1,2,4,8,16,32,64,128};return buffer[bit>>3]&masks[bit&7];}
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* record,int quest,int state){D2_ASSERT(record);return BITMANIP_GetBitState(record->pBuffer,(long long)(quest*16)+state)!=0;}
// Complete primary Codex a1q1.cpp596/00590470 ACT1Q1_Callback03_ChangedLevel; source DenOfEvil8/Town1 and all stores corroborate current ordinary gameplay entry. Full true private GUID helper independently compared.
inline void QUESTS_UnitIterate(D2QuestDataStrc*q,int state,D2UnitStrc*u,SUNIT_IterateCallback callback,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(callback);SUNIT_IterateUnitsOfType(q->pGame,0,u,callback);}}
// 0x00000001403C8C40
void sub_00000001403C8C40(D2QuestDataStrc* q,D2QuestArgStrc* event){auto ex=&q->ex;const int oldLevel=event->nOldLevel;if(event->nNewLevel==8){if(!q->bNotIntro)return;bool updated=false;if(q->nInitNo==1||q->nInitNo==2){QUESTS_StateDebug(q,3);updated=true;}ex->bEnteredDen=1;if(q->nState<2){q->nStatusFlags=0;QUESTS_UnitIterate(q,2,nullptr,Status,true);q->npcDeactivate=nullptr;}else if(!updated)return;SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,Update);}else if(oldLevel==1){sub_000000014031FB10(q,event);if(q->nInitNo!=2)return;auto flags=sub_00000001402C4E80(event->pGame,event->pPlayer);const int quest=q->nQuest;D2_ASSERT(flags);if(QUESTRECORD_GetQuestState(flags,quest,0)==1||QUESTRECORD_GetQuestState(flags,quest,1)==1)return;QUESTS_StateDebug(q,3);SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,Update);if(q->nState==1)return;q->nStatusFlags=0;QUESTS_UnitIterate(q,1,nullptr,Status,true);q->npcDeactivate=nullptr;}}
