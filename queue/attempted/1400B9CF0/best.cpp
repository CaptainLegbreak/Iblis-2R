#include "D2Assert.h"
// Complete MONSTER_UpdateCollisionForMode, Monster.cpp1806, with complete
// collision/path/motion inline helpers. Current physical layouts are labelled.
struct Coord { int x,y; };
struct StaticPath { char prefix[0x10]; Coord game; };
struct DynamicPath { unsigned short fractionalX,x,fractionalY,y; char gap8[0x54]; int pattern; int gap60; int moveMask; };
struct Vec3 { int x,y,z; };
struct Motion { unsigned flags; char gap4[0xC]; Vec3 b; char gap1C[0xC]; Vec3 c; char gap34[8]; int clientZ; };
struct Gfx { char prefix[0x448]; Motion* motion; };
struct Unit { int type; char gap4[0x34]; union { StaticPath* staticPath; DynamicPath* path; }; char gap40[0x38]; Gfx* gfx; char gap80[0xA4]; unsigned flags; };
struct Grid { int x,y,width,height; char gap10[0x10]; unsigned short* masks; };
struct Room { char prefix[0x38]; Grid* collision; };
// iblis: differs same room/unit pointer layouts under local semantic views.
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs same coordinate membership room API under local room view.
Room* COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
void PARTICLE_ResetGfxMotion(Unit*); // 0x00000001400B25E0
__forceinline int UnitX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->game.x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int UnitY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->game.y;default:if(u->path)return u->path->y;return 0;}}
__forceinline void ResetMask(Room*r,int x,int y,unsigned short mask){r=COLLISION_GetRoomBySubTileCoordinates(r,x,y);if(r){auto g=r->collision;if(g){auto p=g->masks;if(p){p+=(long long)(x-g->x)+(long long)(g->width*(y-g->y));*p&=~mask;}}}}
__forceinline void SetMask(Room*r,int x,int y,unsigned short mask){r=COLLISION_GetRoomBySubTileCoordinates(r,x,y);if(r){auto g=r->collision;if(g){auto p=g->masks;if(p){p+=(long long)(x-g->x)+(long long)(g->width*(y-g->y));*p|=mask;}}}}
__forceinline void Pattern(Unit*u,int p){D2_ASSERT(u->type!=5);u->path->pattern=p;}
__forceinline DynamicPath* GetPath(Unit*u){D2_ASSERT(u->type!=5);return u->path;}
__forceinline void MoveMask(DynamicPath*p,int v){p->moveMask=v;}
__forceinline Gfx* GetGfx(Unit*u){if(!u)return 0;return u->gfx;}
__forceinline Motion* GetMotion(Unit*u){auto g=GetGfx(u);if(g)return g->motion;return 0;}
__forceinline int ClientZ(Unit*u){auto m=GetMotion(u);return m?m->clientZ:0;}
__forceinline void ReplaceFlag(Unit*u){auto m=GetMotion(u);if(m)m->flags=(m->flags&~1u)|8;}
__forceinline void FlagMask(Unit*u,int set){auto m=GetMotion(u);if(m){if(set)m->flags|=0x20;else m->flags&=~0x20u;}}
__forceinline void VectorB(Unit*u,int x,int y,int z,int shift){auto m=GetMotion(u);if(m){if(shift){m->b.x=(int)((unsigned)x<<11);m->b.y=(int)((unsigned)y<<11);m->b.z=(int)((unsigned)z<<11);}else{m->b.x=x;m->b.y=y;m->b.z=z;}}}
__forceinline void VectorC(Unit*u,int x,int y,int z,int shift){auto m=GetMotion(u);if(m){if(shift){m->c.x=(int)((unsigned)x<<11);m->c.y=(int)((unsigned)y<<11);m->c.z=(int)((unsigned)z<<11);}else{m->c.x=x;m->c.y=y;m->c.z=z;}}}
// Current API order: mode first, unit second (all incoming values consumed).
// 0x00000001400B9CF0
void MONSTER_UpdateCollisionForMode(int mode,Unit*u){
if(mode==12){if(u)u->flags&=~14u;ResetMask(UNITS_GetRoom(u),UnitX(u),UnitY(u),0x1000);ResetMask(UNITS_GetRoom(u),UnitX(u),UnitY(u),0x100);Pattern(u,5);MoveMask(GetPath(u),0);if(ClientZ(u))return;PARTICLE_ResetGfxMotion(u);ReplaceFlag(u);FlagMask(u,1);VectorB(u,0,0,2,1);VectorC(u,0,0,0xA0,0);}
else if(mode==14||mode==10){if(u)u->flags|=14;SetMask(UNITS_GetRoom(u),UnitX(u),UnitY(u),0x1000);SetMask(UNITS_GetRoom(u),UnitX(u),UnitY(u),0x100);Pattern(u,1);MoveMask(GetPath(u),0x3C01);if(!ClientZ(u))return;ReplaceFlag(u);FlagMask(u,0);VectorB(u,0,0,-8,1);VectorC(u,0,0,0,0);}
}
