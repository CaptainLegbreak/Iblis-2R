#include "D2Assert.h"
struct Unit;struct Game{char gap[0x106];unsigned char version;};struct Path{char gap[0x70];Unit*target;};struct Ai{char gap[0x60];Game*game;int guid,type;};struct Mon{char gap[0x38];Ai*ai;};struct Stats;struct Combat;struct Unit{int type,classId,id,mode;Mon*data;char gap18[0x20];Path*path;char gap40[0x48];Stats*stats;char gap90[0x78];Combat*combat;char gap110[0x14];unsigned flags;char gap128[0x95];unsigned char version;};
struct Damage{char gap[4];unsigned short result;char rest[0x12];int phys;char tail[0x164];};struct Combat{void*unknown;int aType,aId,dType,dId;Damage damage;Combat*next;};struct Skill{char gap[0x190];unsigned calc[4];};struct Record;struct StatRecord;
void* GetSkill(unsigned char,int); // 0x0000000140067390
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs ordinary SUnit718/754 two actual inputs retained.
Unit* Lookup(Game*,int,int); // 0x000000014032BC80
Record* Row(unsigned char,int); // 0x00000001400DD5D0
int Total(Stats*,int,StatRecord*); // 0x000000014020BB70
int MaxLife(Unit*); // 0x000000014020FA50
int Eval(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs same ordinary caster prefix/formula bits and five actual inputs.
void Set(Unit*,int,int,unsigned short); // 0x000000014020E5D0
void Drain(Game*,Unit*,Unit*,int,bool); // 0x000000014034FC30
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;return p->target!=u?p->target:nullptr;}
// Labelled Win64 identity view of actual equality, no tag assumptions or extraaccesses.
inline Damage* Find(Unit*u,Unit*t){if(!u||!t)return nullptr;for(auto c=u->combat;c;c=c->next)if(c->aType==u->type&&c->aId==u->id&&c->dType==t->type&&c->dId==t->id)return &c->damage;return nullptr;}
inline Unit* Owner(Unit*u){if(!u||u->type!=1)return nullptr;auto a=u->data?u->data->ai:nullptr;if(!a||!a->game)return nullptr;return Lookup(a->game,a->type,a->guid);}
inline int Stat(Unit*u,int id,unsigned short layer){if(!u||!u->stats)return 0;auto r=Row(u->version,id);if(!r)return 0;return Total(u->stats,(id<<16)+layer,(StatRecord*)r);}
// Full primary StatsEx745 nullable UnitGetStatValue (distinct from asserting ItemStat wrapper), AiGeneral509 MinionOwner and SUnitDmg combat search.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// The file's min/max are macros: the second operand is evaluated twice (two stat reads below).
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#define D2_MAX(a, b) ((a) < (b) ? (b) : (a))


// 0x00000001404171C0
int SKILLS_SrvDo127_SuckBlood(Game* pGame, Unit* pUnit, int nSkillId, int nSkillLevel)
{
    const Skill* pSkillsTxtRecord = (const Skill*)GetSkill(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    Unit* pTarget = Target(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if(pUnit)pUnit->flags|=0x40;
    Damage* pDamage = Find(pUnit, pTarget);
    if (!pDamage)
    {
        return 0;
    }

    if (pDamage->result & 1)
    {
        Unit* pOwner = nullptr;
        if (pUnit->type == 1)
        {
            pOwner = Owner(pUnit);
            if (!pOwner)
            {
                pOwner = pUnit;
            }
        }

        int nLife = Stat(pOwner, 6, 0);
        const int nMaxLife = MaxLife(pOwner);
        const int nAmount = D2_MIN(pDamage->phys, Stat(pTarget, 6, 0));
        nLife += DATATBLS_ApplyRatio(nAmount, Eval(pGame->version, pUnit, pSkillsTxtRecord->calc[0], nSkillId, nSkillLevel), 100);
        nLife = D2_MIN(D2_MAX(nLife, 1), nMaxLife);
        Set(pOwner, 6, nLife, 0);
    }

    Drain(pGame, pUnit, pTarget, 0, true);
    return 1;
}
