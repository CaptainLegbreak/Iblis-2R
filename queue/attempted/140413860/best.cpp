#include "D2Assert.h"
// Full AiUtil1513 ResolveTargetOverride, current six-input ordering and source-known helper hierarchy.
struct Unit;struct Game{char p0[0x2230];Unit*players[128],*monsters[128],*objects[128],*items[128],*missiles[128];};
struct Monster{char p0[0x48];unsigned targetId,targetType;};
struct Seed{unsigned low,high;};struct Path{unsigned short p0,x,p4,y;char p8[8];int staticX,staticY;};
struct Unit{int type,cls,id,mode;Monster*monster;char p18[0x10];Seed seed;char p30[8];Path*path;char p40[0xE4];unsigned flags,flagsEx;char p12C[0x2C];Unit*next;};
struct RoomEx;struct Room{char p0[0x18];RoomEx*extra;};struct CoordList{char p0[0x28];int index;};
// Existing independently matched413680 establishes 112-byte callback argument view. Unknown members untouched.
struct Args{Unit*target;Unit*alternative;char opaque10[8];int distance,alternativeDistance,maxDistance,unknown24,area,unknown2C;bool collision;char opaque31[0x3F];};
static_assert(sizeof(Args)==0x70,"established callback argument extent");
int Alignment(Unit*); // 0x0000000140255080
Room*UNITS_GetRoom(Unit*); // 0x000000014027EBF0
int Collision(Unit*,Unit*,int); // 0x0000000140282EB0
Room*Lookup(Room*,int,int); // 0x000000014029DA80
CoordList*FindCoord(RoomEx*,int,int); // 0x00000001402E72C0
__declspec(noinline) static Unit**Hash(int,Game*,unsigned);
// Complete independently exact generic hash body; real external API boundary retained, no fictitious clobbers.
// 0x0000000140377260
static Unit**Hash(int type,Game*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
void SetAlignment(Unit*,unsigned char,int); // 0x0000000140379F40
int Distance(Unit*,Unit*); // 0x00000001404130C0
Unit*Search(Game*,Unit*,Args*,void*,int); // 0x0000000140414A50
__forceinline Unit*Server(Game*g,int type,unsigned id){D2_ASSERT(g);auto b=Hash(type,g,id);if(!b)return nullptr;for(auto u=*b;u;u=u->next)if(u->id==id)return u;return nullptr;}
__forceinline Monster*Data(Unit*u){if(u&&u->type==1)return u->monster;return nullptr;}
__forceinline unsigned Override(Unit*u){auto d=Data(u);return d?d->targetType:0;}
__forceinline unsigned GUID(Unit*u){auto d=Data(u);return d?d->targetId:0;}
__forceinline void Clear(Unit*u){auto d=Data(u);if(d){d->targetId=0;d->targetType=0;}}
__forceinline unsigned long long Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
__forceinline int RollMasked(Seed*s,int max){return Random(s)&(max-1);}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
__forceinline int CoordIndex(Room*r,int x,int y){auto room=Lookup(r,x,y);if(!room)return 0;auto list=FindCoord(room->extra,x/5,y/5);return list?list->index:-1;}
__forceinline int Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return(u->flagsEx&0x4000000)!=0;}}
__forceinline int Valid(Unit*u){if(!u)return 0;switch(u->type){case 0:case 1:return !Dead(u);case 3:return 1;}return 0;}
// 0x0000000140413860
int sub_0000000140413860(Game*g,Unit*u,int check,int eligible,Unit**out,int*outDistance){
 Unit*target=nullptr;int distance=0;if((u?u->type:6)!=1)return 0;unsigned kind=Override(u);if(!kind)return 0;
 switch(kind){
 case 1:target=Server(g,0,GUID(u));if(!target){Clear(u);return 0;}distance=Distance(target,u);if(eligible&&Collision(target,u,4)){Clear(u);return 0;}break;
 case 2:target=Server(g,1,GUID(u));if(!target){Clear(u);return 0;}distance=Distance(target,u);if(eligible&&Collision(target,u,4)){Clear(u);return 0;}break;
 case 4:target=Server(g,3,GUID(u));if(!target){Clear(u);return 0;}distance=Distance(target,u);if(eligible&&Collision(target,u,4)){Clear(u);return 0;}break;
 case 3:{int align=Alignment(u);if(align==1){if(RollMasked(&u->seed,2))SetAlignment(u,2,1);else SetAlignment(u,0,1);}else if(RollMasked(&u->seed,2)){if(align==0)SetAlignment(u,2,1);else if(align==2)SetAlignment(u,0,1);}
 Args arg;arg.target=nullptr;arg.alternative=nullptr;arg.distance=0x7FFFFFFF;arg.alternativeDistance=0x7FFFFFFF;
 if(!eligible){int area=CoordIndex(UNITS_GetRoom(u),X(u),Y(u));arg.collision=check!=0;arg.maxDistance=35;arg.area=area;Search(g,u,&arg,nullptr,4);}else Search(g,u,&arg,nullptr,5);
 target=arg.target;distance=arg.distance;SetAlignment(u,(unsigned char)align,1);break;}
 default:Clear(u);return 0;
 }
 if(Valid(target)){*out=target;*outDistance=distance;return 1;}Clear(u);return 0;
}
