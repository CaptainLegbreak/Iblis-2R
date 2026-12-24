#include "D2Assert.h"
extern "C" float ceilf(float); // 0x0000000141518C38
extern "C" void* memset(void*,int,unsigned long long);
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x18];int step;unsigned char triggered;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400C5F30{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[0x20];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x84];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
void* GetSkill(unsigned char,int); // 0x0000000140067390
Unit* Server(Game*,int,int); // 0x000000014032BC80
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_0000000140399200(Game*,Unit*); // 0x0000000140399200
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x000000014028D240
// iblis: differs equivalent actual ordinary ownerpointer andunsignedcalc bitrepresentation, fullfiveformals retained.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return(unsigned)u->classId;}
// Non-original unsigned low32 ClassId representation preserves nullUINT_MAX conversion to actual intrecordindex.
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}
inline int Dead(Unit*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:if(u->mode==0||u->mode==17)return 1;return 0;case 1:if(u->mode==0||u->mode==12)return 1;return 0;}if(u->flagsEx&0x4000000)return 1;return 0;}
inline int Step(Unit*u){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)return*field;}}return 0;}
inline void SetStep(Unit*u,int value){if(u&&u->type==3){auto data=u->data;if(data){auto field=&data->step;if(field)*field=value;}}}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path){D2_ASSERT(u->path);return u->path->x;}return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path){D2_ASSERT(u->path);return u->path->y;}return 0;}}
// Non-original two-word publication view keeps the full public64-bit SEED roll result; actual positive-max branch placement retained.
__forceinline unsigned long long Random(Seed*s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)value;s->high=(unsigned)(value>>32);return value;}
inline unsigned int Limited(Seed* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(Random(pSeed)) % nMax;
    return static_cast<unsigned int>(Random(pSeed)) & (nMax - 1);
}

struct D2MissileStrc{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char pad44[0x24];int castId;char pad6C[0x2C];};
Unit* Create(Game*,D2MissileStrc*); // 0x00000001403AEEA0
// iblis: differs actualsourceknown gameplay gamepointer; full parameterrecord pointer API.
struct Record_1400670E0{char pad[0x3D];union{unsigned char flags;struct{unsigned char b0:1,b1:1,b2:1,b3:1,b4:1,b5:1;};};};
Record_1400670E0* MonsterRecord(unsigned char,int); // 0x00000001400670E0
int CanPet(Game*,Unit*,Unit*,int); // 0x000000014032E560
int CanAlly(Game*,Unit*,Unit*,int); // 0x000000014032E600
// iblis: differs equivalent known ordinary game/unit types, fouractual gameplay targetingformals.
int RollDamage(Unit*,int,int,int); // 0x00000001403975C0
StatRecord* Cost(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs actualshared StatRecord pointerview passedunchangedtoGetTotal.
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
int MaxLife(Unit*); // 0x000000014020FA50
void SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs real254410 definition ushortlayer, fullzero layerretained.
void Overlay(Unit*,int); // 0x000000014023A360
__forceinline int Stat(Unit*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=Cost(u->version,stat);if(!record)return 0;return GetTotal(list,stat<<16,record);}
inline Seed* UnitSeed(Unit*u){D2_ASSERT(u);return&u->seed;}
inline int MONSTERS_IsDemon(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return 0;
    Record_1400670E0* pRecord = MonsterRecord(pUnit->version, pUnit->classId);
    if (!pRecord)
        return 0;
    return (pRecord->flags >> 5) & 1;
}

inline bool MONSTERS_HasFlag(Record_1400670E0* pRecord, int nFlag)
{
    return (pRecord->flags & nFlag) != 0;
}

inline bool MONSTERS_IsUndead(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return 0;
    Record_1400670E0* pRecord = MonsterRecord(pUnit->version, pUnit->classId);
    if (!pRecord)
        return 0;
    return pRecord->b3 ? 1 : pRecord->b4 ? 1 : 0;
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
    if (pMissilesTxtRecord->hitPar[0] && pOwner && (CanPet(pGame, pOwner, pUnit, nSkillId) || CanAlly(pGame, pOwner, pUnit, nSkillId)))
    {
        Skill* pSkillsTxtRecord = reinterpret_cast<Skill*>(GetSkill(pGame->version, nSkillId));
        if (!pSkillsTxtRecord)
            return 1;

        const int nMin = Evaluate(pGame->version, pOwner, pSkillsTxtRecord->calc[0], nSkillId, nLevel) << 8;
        const int nMax = Evaluate(pGame->version, pOwner, pSkillsTxtRecord->calc[1], nSkillId, nLevel) << 8;
        int nRand = Limited(UnitSeed(pMissile), nMax - nMin) + nMin;
        if (nRand <= 0)
            nRand = RollDamage(pMissile, 21, 22, -1);

        const int nHp = Stat(pUnit, 6) + nRand;
        const int nMaxHp = MaxLife(pUnit);
        SetUnitStat(pUnit, 6, nHp < nMaxHp ? nHp : nMaxHp, 0);
        if (pMissilesTxtRecord->overlay > 0)
            Overlay(pUnit, pMissilesTxtRecord->overlay);
        if (pMissilesTxtRecord->hitPar[2] == 1 || pMissilesTxtRecord->hitPar[2] == 3)
            return 1;
        return 0;
    }

    bool bHit = false;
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
        return 4;
    }

    if (bHit)
    {
        if (pMissilesTxtRecord->hitPar[2] == 2 || pMissilesTxtRecord->hitPar[2] == 3)
            return 3;
    }
    else if (pMissilesTxtRecord->hitPar[11] <= 0)
        return 4;
    return 2;
}
