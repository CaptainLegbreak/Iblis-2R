#include "D2Assert.h"
struct Unit;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;char p107[0x170-0x107];int frame;};
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual submitted3772D0 definition returns the unit pointer and accepts Game*, unlike old void declarations whose callers ignored it; this caller consumes the real owner result.
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
// Real signed Skill/Level fields from Cmn Missile.cpp163/187.
// Non-original nested nullable getter phase, same actual field/int return, validated independently in siblingHit4/11/29.
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->level;}return 0;}
struct Skills{char p0[0x70];unsigned auraFilter;char p74[0x80-0x74];int auraLength;char p84[0xA2-0x84];short state;};struct Object_1402019A0;
void* GetSkills(unsigned char,int); // 0x14006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int Evaluate(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
struct D2DataTablesStrc{char p0[0x2D0];int states;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->states;}
struct D2UnitStrc;
void sub_00000001403ACD00(D2UnitStrc*,void*,int); // 0x1403ACD00
// non-original explicit physical return view: this caller/complete primary consumes the aura-check EAX result; existing verified wrapper declared it void because its other caller ignored that result. Canonical declaration retained.
inline int AuraCheck(Unit*u,Unit*t,unsigned filter){using Fn=int(*)(D2UnitStrc*,void*,int);return reinterpret_cast<Fn>(sub_00000001403ACD00)(reinterpret_cast<D2UnitStrc*>(u),t,(int)filter);}
struct Event_1403EACC0;
void ApplyState(Event_1403EACC0*); // 0x1403AEF40
struct StateList;
struct Curse{Unit*caster;Unit*target;int skill,level,duration,stat,value,state;void*callback;};
static_assert(sizeof(Curse)==48,"actual48B state effect");
// non-original explicit current caller return view; actual primary returns the state list, while established declaration-only view is void. Real48B Curse roles retained.
inline StateList* Apply(Curse*c){using Fn=StateList*(*)(Event_1403EACC0*);return reinterpret_cast<Fn>(ApplyState)(reinterpret_cast<Event_1403EACC0*>(c));}
void AuraStats(Unit*,StateList*,const Skills*,int,int); // 0x140466D20
// Full primary MissMode.cpp2180 plus verified93847unpaired45EF10, anchored srvhit21.
// 0x00000001403FBD70
int MISSMODE_SrvHit21_BattleCry(Game* game, Unit* missile, Unit* target)
{
    Unit* owner = Owner(game, missile);
    if (!owner || !target)
        return 1;

    const int skill = Skill(missile);
    const int level = Level(missile);
    const Skills* record = reinterpret_cast<const Skills*>(GetSkills(game->version, skill));
    if (!record || record->state < 0 || record->state > StateCount(game->version))
        return 1;

    unsigned filter = record->auraFilter;
    if (filter)
        filter = 0xA783;
    if (!AuraCheck(owner, target, filter))
        return 1;

    // non-original: snapshot the real formula code before constructing the parameter record.
    // No call or observable field mutation intervenes; this retains the retail evaluation phase.
    const int formula = record->auraLength;
    // non-original explicit construction phases; every real48B field is initialized before publication.
    Curse curse;
    curse.stat = 0;
    curse.value = 0;
    curse.caster = owner;
    curse.target = target;
    curse.skill = skill;
    curse.level = level;
    curse.duration = Evaluate(game->version, reinterpret_cast<Object_1402019A0*>(owner), formula, skill, level);
    curse.state = record->state;
    curse.callback = nullptr;
    StateList* list = Apply(&curse);
    if (list)
        AuraStats(target, list, record, skill, level);
    return 0;
}
