#include "D2Assert.h"
// Full primary PATH_UpdateTargetUnit Path.cpp1677, identified at complete CalcPath call+116. D2R cache and return-code updates follow current whole source-known flow.
struct Unit;struct ObjectRecord{char gap[0xFA];unsigned char door;char gapFB;unsigned char side;};struct ObjectData{ObjectRecord*record;};
struct Path{unsigned short fracX,x,fracY,y;char gap8[8];unsigned short targetX,targetY;char gap14[0x2C];Unit*owner;unsigned flags;char gap4C[0x24];Unit*target;char gap78[8];float direction;char gap84[9];unsigned char speed;char gap8E[0x2F3];unsigned char cached;};
struct StaticPath{char gap[0x10];int x,y;};
struct Unit{unsigned type;char gap4[0xC];ObjectData*data;char gap18[0x20];union{Path*dynamic;StaticPath*fixed;};};
struct Info{char gap[0x38];Path*path;};
extern float g_00000001418B32E0[512]; // 0x00000001418B32E0
inline unsigned X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->x;}if(u->dynamic){D2_ASSERT(u->dynamic);return u->dynamic->x;}return 0;}
inline unsigned Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->y;}if(u->dynamic){D2_ASSERT(u->dynamic);return u->dynamic->y;}return 0;}
inline int IsDoor(Unit*u){D2_ASSERT(u);if(u->type==2)return u->data->record->door;return 0;}
inline bool Vertical(Unit*u){D2_ASSERT(u->type==2);return u->data->record->side==1;}
inline unsigned char AdvanceDoor(Info*info){Path*path=info->path;Unit*target=path->target;D2_ASSERT(IsDoor(target));if(Vertical(target)){if(path->y<Y(target))path->targetY-=2;else path->targetY+=2;}else{if(path->x<X(target))path->targetX-=2;else path->targetX+=2;}return 4;}
// Full PathUtil404 AdvanceTowardsTarget, current float direction representation and literal FOG cosine/sine LUT expansion.
// Modern unit direction accessor rejects tile kind5 at the actual third retail assert; nullable dynamic path returns zero.
inline float Direction(Unit*u){D2_ASSERT(u->type!=5);if(u->dynamic)return u->dynamic->direction;return 0;}
inline void Advance(Path*p){D2_ASSERT(p);D2_ASSERT(p->target);unsigned char dir=(unsigned char)(int)Direction(p->target);int angle=(int(dir)*8-int(p->speed)*256)&0x1FF;float f=float(p->speed);p->targetX+=(unsigned short)(int)(g_00000001418B32E0[(angle+128)&511]*f);p->targetY+=(unsigned short)(int)(g_00000001418B32E0[angle]*f);}
// 0x00000001402241A0
unsigned char sub_00000001402241A0(Info*info){Path*path=info->path;Unit*target=path->target;if(target){
 // Modern retained-target cache gate: owner monster +path flag10 +cache381 leaves existing target coordinates.
 if(!((path->flags&0x10)&&path->owner->type==1&&path->cached)){path->targetX=X(target);path->targetY=Y(target);}
 if(path->targetX==0&&path->targetY==0)return 0;
 switch(target->type){case 4:return 4;case 2:if(!IsDoor(target))return 2;return AdvanceDoor(info);case 0:case 1:if(path->speed)Advance(path);return 1;default:return 1;}
 }return 1;}
