// Non-original StaticPath32Prefix names only the independently proved int-coordinate view at10/14; not the unrelated packed short-path registry type.
// Full primary SkillMonst1354 + supported57BC40; current source-known gameplay roles. Actual CLIENTS coordinate wrappers and DWORDcounts, full event API retained.
// 0x0000000140478660  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo095_MonInferno (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// one frame of a monster inferno, a missile toward the target with a level-scaled velocity, and the next
// frame scheduled while the inferno state lasts.
#include "D2Assert.h"

struct D2DynamicPathStrc{unsigned short unused,x,unused4,y;};

struct StaticPath32Prefix
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct SkillList;struct Stats;struct EventLocal;
struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        StaticPath32Prefix* pStaticPath;               // +0x38
    };
char gap40[0x48];Stats*stats;char gap90[0x70];SkillList*skills;char gap108[0x1c];unsigned flags;char gap128[0x20];EventLocal*events;char gap150[0x6d];unsigned char version;
};

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
    char _unk0x107[0x69];
    int frame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
    char _unk0x6A[0x126];
    unsigned int dwCalc[4];                          // +0x190
};

struct Record_1400DD730
{
    char _unk0x00[0xC0];
    unsigned char nVel;                              // +0xC0
    unsigned char nVelLev;                           // +0xC1
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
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
    unsigned char pad0044[0x2C];
    int nInitFunc;                                   // +0x70
    int nInitArg;                                    // +0x74
    unsigned char pad0078[0x20];
};

inline int PATH_GetXPosition(D2DynamicPathStrc* pPath){D2_ASSERT(pPath);return pPath->x;}
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath){D2_ASSERT(pPath);return pPath->y;}
void* SKILLS_GetSkillsTxtRecord(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype


Record_1400DD730* DATATBLS_GetMissilesTxtRecord(unsigned char nItemsTxtVersion, int nId);   // 0x00000001400DD730
// iblis: differs source-proven current physical missile prefix exposes velocity bytesC0/C1 within canonical record extent.
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
D2UnitStrc* sub_0000000140407790(D2GameStrc*, D2MissileStrc*);   // 0x0000000140407790
int sub_00000001404784D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404784D0
// iblis: differs complete verified4784D0 uses same ordinary game/unit pointer prefixes and intresult; full twoformals retained.
void sub_00000001404782B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pMissile, int nSkillId, int nSkillLevel);   // 0x00000001404782B0
void sub_0000000140478590(const D2SkillsTxt* pSkillsTxtRecord, D2UnitStrc* pUnit);   // 0x0000000140478590

int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs actual source-known gameplay casterpointer and unsigned formula-bit representation; all five formals retained.

void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nExpireFrame, void* nCustomId, int nCustomParam, int nUnk, int nLast);   // 0x0000000140336310
// iblis: differs same ordinary game/unit prefixes, canonical unsigned frame and full eight formals retained.

inline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if(pUnit->pDynamicPath)return PATH_GetXPosition(pUnit->pDynamicPath);return 0;
    }
}

inline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if(pUnit->pDynamicPath)return PATH_GetYPosition(pUnit->pDynamicPath);return 0;
    }
}


struct SkillList{char gap[0x18];D2SkillStrc* used;};
struct Stats{char gap[0x1C];int flags;char gap20[0xB10];unsigned state;};
struct EventLocal{unsigned char type;char gap[0x37];EventLocal*next;};
struct Tables{char gap[0x2D0];int stateCount;char gap2D4[0xE8C];int missileCount;};
struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslots actual DWORDstate/missile counts2D0/1160.
inline int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
inline bool STATES_CheckState(D2UnitStrc*u,int state){if(!u)return false;switch(u->dwUnitType){case 0:case 1:case 3:break;default:return false;}auto v=u->version;D2_ASSERT(v>=1&&v<=3);if(state>=g_aDataTables[v].tables->stateCount)return false;auto stats=u->stats;return stats&&stats->flags<0&&(stats->state&(1u<<state))!=0;}
void DeleteNode(D2GameStrc*,EventLocal*); // 0x0000000140335020
// iblis: differs equivalent actual source-known event-node prefix; full ordinary game/event two-formal ABI.
inline void EVENT_DeleteEvent(D2GameStrc*g,D2UnitStrc*u,int type,int arg){if(u){for(auto e=u->events;e;){auto next=e->next;if(e->type==type)DeleteNode(g,e);e=next;}}}
// Complete ordinary event deletion loop from verified4784D0; source actual0 filter arg unused in public helper.

template<class T>inline const T& Max(const T&a,const T&b){return a<b?b:a;}
// Actual D2MOO macro/standard maximum boundary, no extra arithmetic or calls.
// 0x0000000140478660
int SKILLS_SrvDo095_MonInferno(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = (const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nMissile = pSkillsTxtRecord->wSrvMissileA;
    
    if (nMissile < 0 || nMissile >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nItemsTxtVersion))
    {
        return 0;
    }

    const Record_1400DD730* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nItemsTxtVersion, nMissile);
    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x25;
    missileParams.pOwner = pUnit;
    missileParams.nX = CLIENTS_GetUnitX(pUnit);
    missileParams.nY = CLIENTS_GetUnitY(pUnit);
    missileParams.nSkillLevel = nSkillLevel;
    missileParams.nMissile = nMissile;
    missileParams.nVelocity = pMissilesTxtRecord->nVel + nSkillLevel * pMissilesTxtRecord->nVelLev / 8;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &missileParams.nTargetX, &missileParams.nTargetY))
    {
        sub_00000001404784D0(pGame, pUnit);
        return 0;
    }

    D2UnitStrc* pMissile = sub_0000000140407790(pGame, &missileParams);
    if (!pMissile)
    {
        sub_00000001404784D0(pGame, pUnit);
        return 0;
    }

    sub_00000001404782B0(pGame, pUnit, pMissile, nSkillId, nSkillLevel);
    sub_0000000140478590(pSkillsTxtRecord, pUnit);
    if (pGame->frame < pSkill->nParam1 && STATES_CheckState(pUnit, 12))
    {
        const int nDelay = Max(sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel),1);
        EVENT_DeleteEvent(pGame, pUnit, 1, 0);
        EVENT_DeleteEvent(pGame, pUnit, 0, 0);
        Event(pGame, pUnit, 0, nDelay + pGame->frame, nullptr, 0, 0, 0);
    }
    else
    {
        sub_00000001404784D0(pGame, pUnit);
    }

    return 1;
}
