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

struct D2SkillsTxt {short nSkillId;};
struct D2SkillStrc {D2SkillsTxt* txt;D2SkillStrc* next;int mode;char gap[0x44-0x14];unsigned owner;};
struct D2SkillListStrc {D2SkillStrc* pFirstSkill;};
struct D2UnitStrc {int type;unsigned classId;int id;unsigned mode;char gap[0x100-0x10];D2SkillListStrc* skills;};
struct D2SeedStrc {unsigned low,high;};
// Actual Codex/verified93847 accessors adapted to observed retail members; BC diagnostics absent in retail.
inline unsigned UNITS_GetUnitMode(const D2UnitStrc* u){return u?u->mode:0;}
inline int UNITS_GetUnitType(D2UnitStrc* u){if(!u)return 6;return u->type;}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* u,const char*,int) { unsigned int nId = -1; if (u) nId = u->id; return nId; }
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* u,int id,int owner){if(!u||!u->skills)return nullptr;for(auto* p=u->skills->pFirstSkill;p;p=p->next){if(p->txt->nSkillId==id&&p->owner==owner)return p;}return nullptr;}
inline int SKILLS_GetSkillMode(D2SkillStrc* s){return s?s->mode:0;}
inline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc* s,unsigned n){unsigned long long seed=(unsigned long long)s->low*0x6AC690C5u+s->high;s->low=(unsigned)seed;s->high=(unsigned)(seed>>32);return (unsigned)seed%n;}
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
struct D2TxtRecord_000000014029C050;
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char, unsigned int); // 0x000000014029C050
void StartModeID(D2GameStrc*,D2UnitStrc*,D2SkillStrc*,int,int,int,int,int); // 0x0000000140385130
struct Game;
struct Unit;
void Event(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x0000000140336310
struct Context;
unsigned short OBJRGN_GetTrapMonsterId(Context*); // 0x0000000140336F00
struct Context3EB720;
void Drop(Context3EB720*, int); // 0x00000001403EECE0
struct Context;
void sub_00000001403E6F90(Context*, short); // 0x00000001403E6F90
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

    UNITS_ChangeAnimMode(pOp->hObject, 1);
    if (SEED_RollLimitedRandomNumber(pOp->pSeed, 10000) >= 0x2000)
    {
        sub_00000001403E6F90(reinterpret_cast<Context*>(pOp), (short)OBJRGN_GetTrapMonsterId(reinterpret_cast<Context*>(pOp)));
    }

    if ((unsigned int)SEED_RollLimitedRandomNumber(pOp->pSeed, 100) <= 20)
    {
        Drop(reinterpret_cast<Context3EB720*>(pOp), 0);
    }

    const D2ObjectsTxt* pObjectsTxtRecord = reinterpret_cast<D2ObjectsTxt const*>(sub_000000014029C050(pOp->pGame->nDataSet, pOp->nObjectIdx));
    Event(reinterpret_cast<Game*>(pOp->pGame), reinterpret_cast<Unit*>(pOp->hObject), 1, pOp->pGame->dwGameFrame + 1 + ((unsigned int)pObjectsTxtRecord->dwFrameCnt[1] >> 8), nullptr, 0, 0, 0);
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}

