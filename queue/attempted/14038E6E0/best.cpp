// 0x000000014038E6E0  Source/D2Game/Quests/a5q5.cpp
// Adapted from Iblis-Codex ACT5Q5_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a5q5.cpp) and D2MOO (MIT): an
// Ancient falls: its statue is marked for respawn and hit by the death missile; when the last one falls the quest is
// done, the killer is rewarded (Rite of Passage) and the arreat summit portal object appears.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc {char pad[0x20];D2ActiveRoomStrc* pRoom;};
struct D2ActiveRoomStrc;
struct D2BitBufferStrc {unsigned char* buffer;};
struct QuestControl;
struct D2QuestDataStrc;

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;unsigned char pad0008[8];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned classId;unsigned id;char pad000C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
    char pad0040[0x48];void* stats;char pad0090[0xC8];D2UnitStrc* next;char pad0160[0x5D];unsigned char version;
};

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char gap[0x21D8-0x105];QuestControl* control;char hashgap[0x2230-0x21E0];D2UnitStrc* players[128];D2UnitStrc* monsters[128];D2UnitStrc* objects[128];D2UnitStrc* items[128];D2UnitStrc* missiles[128];
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x3];
    unsigned char bTimerActive;                      // +0x04
    char _unk0x05[0x7];
    int nActivePortalCount;                          // +0x0C
    unsigned char active;                            // +0x10
    unsigned char bActivatable;                      // +0x11
    char _unk0x12[0x2];
    int nAncientStatueGUID[3];                       // +0x14
    int nAncientMonsterGUID[3];                      // +0x20
    unsigned char bAncientMonsterSpawned[3];         // +0x2C
    char _unk0x2F[0x1];
    int nAncientStatueObjectMode[3];                 // +0x30
    unsigned char bAncienStatueRespawned[3];         // +0x3C
    char _unk0x3F[0x1];
    int nAncientsSpawned;                            // +0x40
    int nAncientsAlive;                              // +0x44
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x68[0x2A0];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006C[0x2C];
};

struct QuestControl {D2QuestDataStrc* first;char gap[0x24];unsigned char fx;};
void QUESTS_CreateTimer(D2QuestDataStrc*,QUESTTIMER,int); // 0x00000001403669E0
int Timer(D2GameStrc*,D2QuestDataStrc*); // 0x000000014038D150
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0
// Complete unchanged submitted Units.cpp body, privately visible for caller analysis; no rework/queue edit.
namespace Rooms {static __declspec(noinline) D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);}
// 0x000000014027EBF0
D2ActiveRoomStrc* Rooms::UNITS_GetRoom(D2UnitStrc*u){D2_ASSERT(u);switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->pRoom;default:if(u->pDynamicPath)return u->pDynamicPath->pRoom;return 0;}}
#define UNITS_GetRoom Rooms::UNITS_GetRoom
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x0000000140378CE0
int FxCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014036B560
int PartyCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014038E500
int CompletionCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014038E4A0
int StatusCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014038D2D0
void sub_0000000140367870(D2QuestDataStrc*,int,D2UnitStrc*,QUESTUNITITERATE,bool); // 0x0000000140367870
void sub_000000014038E0C0(D2GameStrc*,D2UnitStrc*); // 0x000000014038E0C0
void* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250EA0(void*,int,void*); // 0x0000000140250EA0
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc*,D2UnitStrc*); // 0x000000014030DF30
D2UnitStrc* sub_0000000140407790(D2GameStrc*,D2MissileStrc*); // 0x0000000140407790
void sub_00000001403767C0(int,int,int,int,D2GameStrc*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x00000001403767C0
// Actual verified377260 bucket helper, private to expose its real preserved register set (no specialized clobber stub).
namespace Hash {
static __declspec(noinline) D2UnitStrc** Bucket(int,D2GameStrc*,unsigned);
}
// 0x0000000140377260
D2UnitStrc** Hash::Bucket(int type,D2GameStrc*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,int id){D2_ASSERT(g);auto slot=Hash::Bucket(type,g,id);if(!slot)return nullptr;for(auto u=*slot;u;u=u->next)if(u->id==(unsigned)id)return u;return nullptr;}
inline int UNITS_GetUnitClassId(D2UnitStrc*u,const char*,int){return u?(int)u->classId:-1;}
inline int PATH_GetXPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return *(unsigned short*)((char*)p+2);}
inline int PATH_GetYPosition(D2DynamicPathStrc*p){D2_ASSERT(p);return *(unsigned short*)((char*)p+6);}
inline int UNITS_GetPositionX(const D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nX;default:if(u->pDynamicPath)return PATH_GetXPosition(u->pDynamicPath);return 0;}}
inline int UNITS_GetPositionY(const D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nY;default:if(u->pDynamicPath)return PATH_GetYPosition(u->pDynamicPath);return 0;}}
// Non-original reference view used only after the real GetRoom null assertion returned normally.
// Supported Codex CLIENTS_GetUnitX/Y (Unknown_0045AE90.cpp): no unit assertion.
inline int CLIENTS_GetUnitX(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nX;default:if(u->pDynamicPath){return PATH_GetXPosition(u->pDynamicPath);}return 0;}}
inline int CLIENTS_GetUnitY(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nY;default:if(u->pDynamicPath){return PATH_GetYPosition(u->pDynamicPath);}return 0;}}
inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc*g,D2UnitStrc*u){return sub_000000014030DF30(g,u);}
inline void QUESTS_TriggerFX(D2GameStrc*g,unsigned char fx){g->control->fx=fx;SUNIT_IterateUnitsOfType(g,0,nullptr,FxCallback);}
template<int Q,int N>inline int GetState(D2BitBufferStrc*b){D2_ASSERT(b);return (b->buffer[Q*2+N/8]&(1<<(N&7)))!=0;}
template<int Q,int N>inline void SetState(D2BitBufferStrc*b){D2_ASSERT(b);b->buffer[Q*2+N/8]|=(unsigned char)(1<<(N&7));}
inline int STATLIST_GetUnitBaseStat(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;if(!u->stats)return 0;return sub_0000000140250EA0(u->stats,(stat<<16)+layer,r);}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*g,int id){D2_ASSERT(id>=0);if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=*(D2QuestDataStrc**)((char*)q+0x310))if(q->nQuestId==id)return q;return nullptr;}

static __forceinline void ACT5Q5_SpawnStatueMissile(D2QuestArgStrc* pQuestArg, int nObjectId, D2QuestDataStrc* pQuestData)
{
    D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, nObjectId);
    if (!pObject)
    {
        return;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x420;
    missileParams.pOwner = pQuestArg->pTarget;
    missileParams.pOrigin = pQuestArg->pTarget;
    missileParams.nMissile = 541;
    missileParams.nTargetX = UNITS_GetPositionX(pObject);
    missileParams.nTargetY = UNITS_GetPositionY(pObject);
    missileParams.nSkillLevel = 1;
    missileParams.nCastId = -1;
    sub_0000000140407790(pQuestData->pGame, &missileParams);
}

// 0x000000014038E6E0
void ACT5Q5_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestDataEx->bActivatable || !pQuestDataEx->active || pQuestDataEx->nActivePortalCount)
    {
        return;
    }

    if (!pQuestDataEx->bTimerActive)
    {
        pQuestDataEx->bTimerActive = 1;
        QUESTS_CreateTimer(pQuestData, Timer, 2);
    }

    int nObjectId;
    switch (UNITS_GetUnitClassId(pQuestArg->pTarget, __FILE__, __LINE__))
    {
    case 540:
        pQuestDataEx->bAncienStatueRespawned[2] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[2];
        break;

    case 541:
        pQuestDataEx->bAncienStatueRespawned[0] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[0];
        break;

    case 542:
        pQuestDataEx->bAncienStatueRespawned[1] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[1];
        break;

    default:
        return;
    }

    ACT5Q5_SpawnStatueMissile(pQuestArg, nObjectId, pQuestData);
    QUESTS_TriggerFX(pQuestData->pGame, 18);

    --pQuestDataEx->nAncientsAlive;
    if (pQuestDataEx->nAncientsAlive)
    {
        return;
    }

    pQuestDataEx->bAncientsDefeated = 1;
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    if (pQuestArg->pPlayer)
    {
        D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer);
        if (!GetState<39,0>(pQuestFlags) && STATLIST_GetUnitBaseStat(pQuestArg->pPlayer, 12, 0) >= 20 * (pQuestData->pGame->nDifficulty + 1))
        {
            SetState<39,0>(pQuestFlags);
            SetState<39,13>(pQuestFlags);
            sub_000000014038E0C0(pQuestArg->pGame, pQuestArg->pPlayer);
        }
    }

    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, PartyCallback);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, CompletionCallback);
    QUESTS_StateDebug(pQuestData,5);
    D2UnitStrc* targetSnapshot=pQuestArg->pTarget;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(targetSnapshot);
    D2GameStrc* pGame = pQuestArg->pGame;
    sub_00000001403767C0(2, 561, CLIENTS_GetUnitX(pQuestArg->pTarget), CLIENTS_GetUnitY(pQuestArg->pTarget), pGame, pRoom, 1, 0, 0, nullptr);

    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, pQuestData->nSeqId);
    if (pQuest)
    {
        pQuest->pfSeqFilter(pQuest);
    }

    if (pQuestData->fLastState != 13)
    {
        pQuestData->nStatusFlags = 0;
        sub_0000000140367870(pQuestData, 13, nullptr, StatusCallback, true);
    }
}
