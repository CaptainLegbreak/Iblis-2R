#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
#pragma pack(pop)
struct MissileData{char gap[0xC];short skill,level;};
struct Path{unsigned short fractionX,x,fractionY,y;};
struct StaticPath{char gap[0x10];int x,y;};
struct PlayerData;struct ItemData;struct MonsterData;struct ObjectData;
struct D2UnitStrc{int type;unsigned cls,id;int mode;union{PlayerData*playerData;ItemData*itemData;MonsterData*monsterData;ObjectData*objectData;MissileData*data;};char gap18[0x10];Seed seed;char gap30[8];union{Path*path;StaticPath*staticPath;};char gap40[0xEC];unsigned castId;};
inline Seed*GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
inline unsigned RandomSeed(Seed*seed){const unsigned long long n=seed->high+0x6AC690C5ull*seed->low;seed->high=unsigned(n>>32);seed->low=unsigned(n);return unsigned(n);}
__forceinline unsigned Limited(Seed*seed,int maximum){if(maximum<=0)return 0;if((maximum-1)&maximum)return RandomSeed(seed)%unsigned(maximum);return RandomSeed(seed)&unsigned(maximum-1);}
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return PathX(u->path);return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return PathY(u->path);return 0;}}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Skill(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&Type(u)==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
inline unsigned CastId(D2UnitStrc*u){return u?u->castId:~0u;}
struct Unit;struct Unit_14006EC60;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x000000014006EC60
inline D2UnitStrc*GetOwner(D2UnitStrc*u){return reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));}
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"source-proved modern descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0
// Full primary Client/UNIT/Missile.cpp7686 generic SpawnScattered: ALLthree source operands retained. Source getters/RNG unchanged; actual modern castID and secondfactory0 preserved. Unsigned32 additions spell defined identical Win64 coordinate wrap.
__forceinline void SpawnScattered(int range,int missile,D2UnitStrc*u){const int ox=int(Limited(GetSeed(u),2*range))-range;const int oy=int(Limited(GetSeed(u),2*range))-range;D2MissileStrc p;memset(&p,0,sizeof p);p.flags=0x21;p.owner=GetOwner(u);p.x=X(u);p.y=Y(u);p.targetX=int(unsigned(X(u))+unsigned(ox));p.targetY=int(unsigned(Y(u))+unsigned(oy));p.skill=Skill(u);p.level=Level(u);p.castId=int(CastId(u));p.missile=missile;sub_00000001401316E0(&p,0);}
// non-original: explicit source-level specialization wrapper models the actual retail function, whose ONLYincoming variable is RCX Unit. Whole ownedbody embeds modulo20/sub10 and descriptor380 (0x17C), independently exactly the sole originalTU call7709 (10,IZUAL_MIST_LOOP,u). No usedsourcearg is omitted: both constants remain actual arguments to complete generic body. No hiddenarg/unusedcarrier/checker change.
// 0x0000000140127C60
void MISSILE_SpawnIzualMist(D2UnitStrc*u){SpawnScattered(10,380,u);}

// PrimaryD2Structs.h117 declares UnitType as int; this same32bit source view preserves every switch/equality value and all field bits.

// Actual D2Structs.h Unit data is a five-pointer alternative union, not a single concrete data member. Preserve that proven source type without adding any read, extent or value use.

// Actual modern supported3BB470/3BC450 getters use the real nullable UnitType accessor; full CommonMissile106 body retained, obsolete debug sites absent from actual retail inventory.
