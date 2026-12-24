#include "D2Assert.h"
// Whole ordinary SkillMonst.cpp597 AndarielSpray identity. Retail advances each newly traversed animation frame, preserving the same direction/offset tables and missile construction.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;
struct Skill{char p[0x24];int x,y;};struct Skills{char p[0x18];Skill*used;};
struct Path{unsigned short p,x,p4,y;};struct StaticPath{char p[0x10];int x,y;};
struct Unit{int type;char p4[0x38-4];union{Path*path;StaticPath*staticPath;};char p40[0x5C-0x40];int frame,previous;char p64[0x100-0x64];Skills*skills;};
struct SkillRecord{char p[0x68];short missile;};struct Tables{char p[0x1160];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x140067390
unsigned char sub_000000014023A290(D2UnitStrc*,int,int); // 0x14023A290
int TargetXY(D2GameStrc*,Unit*,int*,int*); // 0x140368A20
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;unsigned char p44[0x24];int castId;unsigned char p6C[0x2C];};
D2UnitStrc* sub_00000001403AEEA0(D2GameStrc*,D2MissileStrc*); // 0x1403AEEA0
extern const unsigned char EightWay[]; // 0x14163C870
extern const unsigned char SprayDirections[8]; // 0x1416335E8
extern const unsigned char SprayOffsets[72]; // 0x14171F890
extern const signed char DirectionX[]; // 0x14163C850
extern const signed char DirectionY[]; // 0x14163C8F0
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->missileCount;}
inline Skill* Used(Unit*u){D2_ASSERT(u);auto p=u->skills;if(!p)return nullptr;return p->used;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// Non-original signed frame-range view names the two observed real animation fields, without padding or fabricated storage.
// 0x14042AC20
int AndarielSpray(D2GameStrc*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!r)return 0;int missile=r->missile;if(missile<0||missile>=MissileCount(g->version))return 0;auto used=Used(u);if(!used)return 0;int x=used->x,y=used->y;if(!x||!y){if(!TargetXY(g,u,&x,&y))return 0;}unsigned char direction=sub_000000014023A290(reinterpret_cast<D2UnitStrc*>(u),x,y);unsigned char index=EightWay[direction]&7;x=X(u);y=Y(u);auto initial=SprayDirections[index];x+=DirectionX[initial];y+=DirectionY[initial];long long last=u->frame>>8;for(long long frame=(u->previous>>8)+1;frame<=last;++frame){if(frame<4||frame>12)continue;unsigned char spray=SprayOffsets[9*index+frame-4];if(spray!=99){x+=DirectionX[spray];y+=DirectionY[spray];}D2MissileStrc params={};params.targetX=x;params.targetY=y;params.flags=0x20;params.owner=reinterpret_cast<D2UnitStrc*>(u);params.origin=reinterpret_cast<D2UnitStrc*>(u);params.level=level;params.missile=missile;sub_00000001403AEEA0(g,&params);}return 1;}
