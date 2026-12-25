#include "D2Assert.h"
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400C5F30{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0x20];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct Record_1401B7560;
Record_1401B7560* GetSkill(unsigned char,int); // 0x0000000140067390
Unit* Server(Game*,int,int); // 0x000000014032BC80
struct Object_1401B5340;
int Evaluate(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
__forceinline unsigned long long Random(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
inline unsigned int Limited(Seed* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(Random(pSeed)) % nMax;
    return static_cast<unsigned int>(Random(pSeed)) & (nMax - 1);
}

struct Record_1400670E0{char pad[0x3D];union{unsigned char flags;struct{unsigned char b0:1,b1:1,b2:1,b3:1,b4:1,b5:1;};};};
Record_1400670E0* MonsterRecord(unsigned char,int); // 0x00000001400670E0
int SUNIT_CanPetBeTargetedBySkill(Game*,Unit*,Unit*,int); // 0x000000014032E560
int SUNIT_CanAllyBeTargetedBySkill(Game*,Unit*,Unit*,int); // 0x000000014032E600
int RollDamage(Unit*,int,int,int); // 0x00000001403975C0
StatRecord* Cost(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x000000014020FA50
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
void UNITS_SetOverlay(Unit*,int); // 0x000000014023A360
// iblis: differs its third argument is left out: the link dropped it and no code sets it here
__forceinline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=Cost(u->version,stat);if(!record)return 0;return GetTotal(list,stat<<16,record);}
inline Seed* UnitSeed(Unit*u){D2_ASSERT(u);return&u->seed;}
inline int MONSTERS_CheckFlag(Record_1400670E0* pRecord, int nFlag)
{
    return pRecord ? pRecord->flags & nFlag : 0;
}

inline int MONSTERS_IsDemon(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return 0;
    Record_1400670E0* pRecord = MonsterRecord(pUnit->version, pUnit->classId);
    if (!pRecord)
        return 0;
    return (pRecord->flags >> 5) & 1;
}

inline int MONSTERS_IsUndead(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return 0;
    Record_1400670E0* pRecord = MonsterRecord(pUnit->version, pUnit->classId);
    if (!pRecord)
        return false;
    return MONSTERS_CheckFlag(pRecord, 8) || MONSTERS_CheckFlag(pRecord, 0x10);
}

inline bool IsHit(int nFilter, Unit* pUnit)
{
    switch (nFilter)
    {
    case 0:
        return true;
    case 1:
        return MONSTERS_IsUndead(pUnit);
    case 2:
        return MONSTERS_IsDemon(pUnit);
    case 3:
        return MONSTERS_IsDemon(pUnit) || MONSTERS_IsUndead(pUnit);
    default:
        return false;
    }
}

inline bool IsHit2(int nFilter, Unit* pUnit)
{
    bool bResult = false;
    switch (nFilter)
    {
    case 0:
        bResult = true;
        break;
    case 1:
        if (MONSTERS_IsUndead(pUnit))
            bResult = true;
        break;
    case 2:
        bResult = MONSTERS_IsDemon(pUnit);
        break;
    case 3:
        if (MONSTERS_IsDemon(pUnit) || MONSTERS_IsUndead(pUnit))
            bResult = true;
        break;
    }
    return bResult;
}

// 0x00000001403A0200
int MISSMODE_SrvHit07_HolyBolt_FistOfTheHeavenBolt(Game* pGame, Unit* pMissile, Unit* pUnit)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->version, ClassId(pMissile));
    if (!pMissilesTxtRecord || !pUnit)
        return 1;

    const int nSkillId = SkillId(pMissile);
    const int nLevel = Level(pMissile);
    Unit* pOwner = Owner(pGame, pMissile);
    if (pMissilesTxtRecord->hitPar[0] && pOwner && (SUNIT_CanPetBeTargetedBySkill(pGame, pOwner, pUnit, nSkillId) || SUNIT_CanAllyBeTargetedBySkill(pGame, pOwner, pUnit, nSkillId)))
    {
        Skill* pSkillsTxtRecord = reinterpret_cast<Skill*>(GetSkill(pGame->version, nSkillId));
        if (!pSkillsTxtRecord)
            return 1;

        const int nMin = Evaluate(pGame->version, reinterpret_cast<Object_1401B5340*>(pOwner), pSkillsTxtRecord->calc[0], nSkillId, nLevel) << 8;
        const int nMax = Evaluate(pGame->version, reinterpret_cast<Object_1401B5340*>(pOwner), pSkillsTxtRecord->calc[1], nSkillId, nLevel) << 8;
        int nRand = Limited(UnitSeed(pMissile), nMax - nMin) + nMin;
        if (nRand <= 0)
            nRand = RollDamage(pMissile, 21, 22, -1);

        const int nHp = Stat(pUnit, 6) + nRand;
        const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
        STATLIST_SetUnitStat(pUnit, 6, nHp < nMaxHp ? nHp : nMaxHp, 0);
        if (pMissilesTxtRecord->overlay > 0)
            UNITS_SetOverlay(pUnit, pMissilesTxtRecord->overlay);
        if (pMissilesTxtRecord->hitPar[2] == 1 || pMissilesTxtRecord->hitPar[2] == 3)
            return 1;
        return 0;
    }

    bool bHit = false;
    bool bValid = true;
    switch (pUnit->type)
    {
    case 0:
        bHit = pMissilesTxtRecord->hitPar[1] == 0;
        break;
    case 1:
        switch (pMissilesTxtRecord->hitPar[1])
        {
        case 0:
            bHit = true;
            break;
        case 1:
            bHit = MONSTERS_IsUndead(pUnit);
            break;
        case 2:
            bHit = MONSTERS_IsDemon(pUnit);
            break;
        case 3:
            bHit = MONSTERS_IsDemon(pUnit) || MONSTERS_IsUndead(pUnit);
            break;
        }
        break;
    default:
        bValid = false;
        break;
    }

    if (bValid)
    {
        if (bHit)
        {
            if (pMissilesTxtRecord->hitPar[2] == 2 || pMissilesTxtRecord->hitPar[2] == 3)
                return 3;
            return 2;
        }
        if (pMissilesTxtRecord->hitPar[11] > 0)
            return 2;
    }
    return 4;
}
