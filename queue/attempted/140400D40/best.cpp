// non-original: selected qualified read of the actual final chance comparison preserves observed native chance home; no new read or fabricated use.
// Complete supported570420 modernTalon count-first source and actual ordinary helper roles. Non-original validated Win64 target identity representation, no extra reads.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char nDataSet;};struct D2DamageStrc;struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct D2SeedStrc{unsigned nLowSeed,nHighSeed;};struct D2SkillStrc{char gap[0x24];int nParam1;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct D2UnitStrc;
struct Path{char gap[0x70];D2UnitStrc*target;};struct MonData{char gap[0x1a];unsigned char flags;};
struct Combat{char gap[8];int selfType,selfId,targetType,targetId;char damage[0x180];Combat*next;};
struct D2UnitStrc{int type,classId,id,mode;MonData*data;char gap18[0x10];D2SeedStrc seed;char gap30[8];Path*path;char gap40[0x48];StatList*stats;char gap90[0x70];SkillList*skills;Combat*combat;char gap110[0x14];unsigned flags;char gap128[0x95];unsigned char version;};
struct D2SkillsTxt{char gap[0x190];int dwCalc[4];};
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x0000000140067390
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
inline void UNITS_SetUnitFlag40(D2UnitStrc*u,int set){if(u){if(set)u->flags|=0x40;else u->flags&=~0x40u;}}
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc*,D2UnitStrc*,int); // 0x000000014032DCA0
void Validate(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
// iblis: differs full currentcaller passes gameRCX/unitRDX, older weakoneformal cannot describe actual two-slot call; return unused.
inline D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int id,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto rec=sub_00000001400DD5D0(u->version,id);if(!rec)return 0;return sub_000000014020BB70(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(rec));}
inline int UNITS_GetUnitType(D2UnitStrc*u){if(!u)return 6;return u->type;}
struct Hireling{char gap[0xc];unsigned act;};Hireling* sub_000000014026DE80(unsigned char,int,int); // 0x000000014026DE80
// Source-known actual version/expansion/class HirelingTxt lookup role, opaque unchanged.
inline unsigned MONSTERS_GetHirelingAct(D2UnitStrc*u){if(u&&u->type==1){auto r=sub_000000014026DE80(u->version,u->version!=1,u->classId);if(r)return r->act;}return 0;}
struct D2MonStatsTxt{char gap[0x3c];unsigned char flags;};const D2MonStatsTxt* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
inline int MONSTERS_GetBossFlag(const D2MonStatsTxt*r,D2UnitStrc*u){if(!u||u->type!=1)return 0;if(!r)r=sub_00000001400670E0(u->version,u->classId);if(!r)return 0;return r->flags&0x40;}
inline bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc*u,unsigned short flag){return u&&u->type==1&&u->data&&(u->data->flags&flag);}
int sub_00000001403B5160(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x000000014028D240
// iblis: differs actual Unit pointerprefix and unsigned32 calc-offsetbits vs canonical signedint, five physicalslots unchanged.
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
inline unsigned SEED_RollRandomNumber(D2SeedStrc*s){unsigned long long v=s->nHighSeed+0x6AC690C5ull*s->nLowSeed;s->nHighSeed=(unsigned)(v>>32);s->nLowSeed=(unsigned)v;return(unsigned)v;}
void sub_0000000140572EB0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,const D2SkillsTxt*,int,int,int); // 0x00000001404009A0
inline D2DamageStrc* sub_000000014044D660(D2UnitStrc*u,D2UnitStrc*t){for(auto p=u->combat;p;p=p->next){if(p->selfType==u->type&&p->selfId==u->id&&p->targetType==t->type&&p->targetId==t->id)return reinterpret_cast<D2DamageStrc*>(p->damage);}return nullptr;}
void sub_000000014056C3E0(D2GameStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x00000001403FF640
void sub_000000014044B2B0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,bool); // 0x000000014034FC30
// 0x0000000140400D40
int SKILLS_SrvDo042_DragonTalon(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    --pSkill->nParam1;
    if (pSkill->nParam1 < 0)
    {
        UNITS_SetUnitFlag40(pUnit, 1);
        return 0;
    }

    if (pSkill->nParam1 > 0)
    {
        UNITS_SetUnitFlag40(pUnit, 0);
        D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, 0);
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    int bKnockback;
    if (pSkill->nParam1 <= 0)
    {
        int nChance = 100;
        const int nTargetLevel = STATLIST_UnitGetStatValue(pTarget, 12, 0);
        int nLevel = nTargetLevel - STATLIST_UnitGetStatValue(pTarget, 12, 0) + nSkillLevel;
        nLevel = nLevel > 1 ? nLevel : 1;
        nLevel = nLevel < nSkillLevel ? nLevel : nSkillLevel;
        if (UNITS_GetUnitType(pTarget) == 0 || MONSTERS_GetHirelingAct(pTarget))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel);
        }
        else if (MONSTERS_GetBossFlag(nullptr, pTarget))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nLevel);
        }
        else if (sub_000000014038E870_CheckTypeFlag(pTarget, 8))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nLevel);
        }

        if (nChance > 0)
            bKnockback = static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < *reinterpret_cast<volatile const int*>(&nChance);
        else bKnockback = 0;

        UNITS_SetUnitFlag40(pUnit, 1);
    }
    else bKnockback = 0;

    sub_0000000140572EB0(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, bKnockback);
    sub_000000014056C3E0(pGame, pUnit, nSkillId, sub_000000014044D660(pUnit, pTarget));
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
