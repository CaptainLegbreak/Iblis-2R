// Adapted from Iblis-Codex OBJECTS_OperateFunction05_Barrel (1.14d, Source/D2Game/Objects/ObjMode.cpp) and D2MOO (MIT).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

struct D2SkillsTxt {short id;};
struct D2SkillStrc {D2SkillsTxt* txt;D2SkillStrc* next;int mode;char gap[0x44-0x14];unsigned owner;};
struct D2SkillListStrc {D2SkillStrc* first;};
struct D2UnitStrc {int type;unsigned classId;int id;unsigned mode;char gap[0x100-0x10];D2SkillListStrc* skills;};
struct D2SeedStrc {unsigned low,high;};
// Actual Codex/verified93847 accessors adapted to observed retail members; BC diagnostics absent in retail.
inline unsigned UNITS_GetUnitMode(const D2UnitStrc* u){return u?u->mode:0;}
inline int UNITS_GetUnitType(D2UnitStrc* u){return u?u->type:6;}
inline int UNITS_GetUnitId(D2UnitStrc* u,const char*,int){return u?u->id:-1;}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* u,int id,unsigned owner){auto* list=u->skills;if(!list)return nullptr;for(auto* p=list->first;p;p=p->next)if(p->txt->id==id&&p->owner==owner)return p;return nullptr;}
inline int SKILLS_GetSkillMode(D2SkillStrc* s){return s?s->mode:0;}
inline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc* s,unsigned n){unsigned long long seed=(unsigned long long)s->low*0x6AC690C5u+s->high;s->low=(unsigned)seed;s->high=(unsigned)(seed>>32);return (unsigned)seed%n;}
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
const D2ObjectsTxt* sub_000000014029C050(unsigned char,int); // 0x000000014029C050
void StartModeID(D2GameStrc*,D2UnitStrc*,D2SkillStrc*,int,int,int,int,int); // 0x0000000140385130
void sub_0000000140336310(D2GameStrc*,D2UnitStrc*,int,int,void*,int,int,int); // 0x0000000140336310
unsigned short sub_0000000140336F00(D2ObjOperateFnStrc*); // 0x0000000140336F00
void sub_00000001403EECE0(D2ObjOperateFnStrc*,int); // 0x00000001403EECE0
void sub_00000001403E6F90(D2ObjOperateFnStrc*,short); // 0x00000001403E6F90
// 0x00000001403EBF20
int OBJECTS_OperateFunction05_Barrel(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject))
    {
        return 0;
    }

    D2_ASSERT(UNITS_GetUnitType(pOp->hPlayer) == 0);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pOp->hPlayer, 1, -1);
    if (pSkill)
    {
        const int nObjectGUID = UNITS_GetUnitId(pOp->hObject, "D2Game\\src\\Objects\\ObjMode.cpp", 2718);
        StartModeID(pOp->pGame, pOp->hPlayer, pSkill, SKILLS_GetSkillMode(pSkill), 2, nObjectGUID, 0, 0);
    }

    sub_000000014027F320(pOp->hObject, 1);
    if (SEED_RollLimitedRandomNumber(pOp->pSeed, 10000) & 0xFFFFE000)
    {
        sub_00000001403E6F90(pOp, (short)sub_0000000140336F00(pOp));
    }

    if ((unsigned int)SEED_RollLimitedRandomNumber(pOp->pSeed, 100) <= 20)
    {
        sub_00000001403EECE0(pOp, 0);
    }

    const D2ObjectsTxt* pObjectsTxtRecord = sub_000000014029C050(pOp->pGame->nDataSet, pOp->nObjectIdx);
    sub_0000000140336310(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + ((unsigned int)pObjectsTxtRecord->dwFrameCnt[1] >> 8), nullptr, 0, 0, 0);
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}

