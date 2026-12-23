// iblis: std:c++17
#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x38-0x18];union{DynamicPath*path;StaticPath*fixed;};char p40[0xE8-0x40];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;int castId;char p130[0x158-0x130];Unit*next;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[3];};
struct Record_1400DD730;
Record_1400DD730* GetMissileRecord(unsigned char,int); // 0x1400DD730
Unit* GetServerUnit(Game*,int,int); // 0x1403772D0
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x1403F17D0
// iblis: differs its full signature; units that only pass its address declare it without one
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->skill;}
inline int Level(Unit*u){if(!u||u->type!=3)return 0;auto d=u->missile;if(!d)return 0;return d->level;}
extern "C" float ceilf(float); // 0x1415A72F8
// Actual names.csv runtime entry declaration avoids assuming CRT builtin purity; same independently established float(float) ABI, no callee body/clobber model.
// Real primary remaining-frame getter, D2R currentFrame representation from independently matched2D76C0.
inline int Remaining(Unit*u){if(u&&u->type==3&&u->missile){auto d=u->missile;return d->totalFrames-(int)ceilf(d->frame/40.0f);}return 0;}
struct Unit_1402CAF80;
template<class T> struct Par_E
{
    T n;
    __forceinline Par_E(T x) : n(x) {}
};
Unit_1402CAF80* SpawnMissile(Game*,Unit_1402CAF80*,int,int,int,Par_E<int>,int,int); // 0x1403AF9F0
// iblis: differs the argument is passed as a small class
// Actual full D2R call expression; parameter evaluation is left to MSVC rather than freezing the earlier93847 explicit-temporary order.
// Full primary MissMode.cpp5089 +supported verified93847unpaired45A3A0, castId addition retained.
// 0x00000001403F5380
int MISSMODE_SrvDo26_Vines_PlagueVines(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record)return 2;const short sub=record->sub[0];if(!sub)return 2;const int frames=Remaining(u);const int param=record->param[0]<1?1:record->param[0];if(!(frames%param)){SpawnMissile(g,reinterpret_cast<Unit_1402CAF80*>(Owner(g,u)),Skill(u),Level(u),u->castId,sub,X(u),Y(u));}return HandleCollision(g,u);}
