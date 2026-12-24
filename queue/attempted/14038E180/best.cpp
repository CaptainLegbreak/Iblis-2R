#include "D2Assert.h"
// Full ObjMode.cpp1338 +Collisn997 bounding box helper +Units846/963 +SUnit607 AttachSound.
// Modern 64-bit cooldown, active modes0/2/6, source-opening collision call removal and sound23 explicitly reflect owned current body.
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct Game;struct Room;struct Unit;
struct Coord{int x,y;};
struct StaticPath{Room*room;int targetX,targetY;Coord coords;};
struct DynamicPath{unsigned short fracX,x,fracY,y;};
struct Unit{int type,cls,id,mode;char p10[0x28];union{StaticPath*fixed;DynamicPath*dynamic;};char p40[0x72];unsigned short sound;char pB4[4];Unit*soundOwner;char pC0[0x64];unsigned flags;char p128[0x10];long long lastTick;char p140[0x38];int cachedType,cachedClass;unsigned sizeX,sizeY;};
struct Context{Game*game;Unit*object,*player;};
struct Box{int left,bottom,right,top;};
int Key(Game*,Unit*); // 0x00000001402D3EE0
void Refresh(Unit*); // 0x0000000140262540
int SizeX(Unit*); // 0x0000000140237600
int SizeY(Unit*); // 0x00000001402376B0
Room*GetRoom(Unit*); // 0x0000000140237CA0
unsigned short Pixel(Room*,int,int,int); // 0x0000000140263330
unsigned short Rectangle(Room*,Box*,unsigned); // 0x0000000140263540
void ChangeMode(Unit*,int); // 0x0000000140238380
void Block(Unit*,Room*,int,int); // 0x0000000140237B70
__forceinline void Coords(Unit*u,Coord*out){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:out->x=u->fixed->coords.x;out->y=u->fixed->coords.y;break;default:if(u->dynamic){out->x=u->dynamic->x;out->y=u->dynamic->y;}else{out->x=0;out->y=0;}break;}}
__forceinline void Cache(Unit*u){if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->sizeX=SizeX(u);u->sizeY=SizeY(u);}}
__forceinline unsigned CachedX(Unit*u){Cache(u);return u->sizeX;}
__forceinline unsigned CachedY(Unit*u){Cache(u);return u->sizeY;}
__forceinline unsigned short CheckSize(Room*r,int x,int y,unsigned sx,unsigned sy,unsigned short mask){if((int)sx<=1&&(int)sy<=1)return Pixel(r,x,y,mask);Box b;b.left=x-sx/2;b.right=b.left+sx-1;b.bottom=y-sy/2;b.top=b.bottom+sy-1;return Rectangle(r,&b,mask);}
__forceinline void Sound(Unit*u,int code,Unit*owner){D2_ASSERT(u);u->sound=(unsigned short)code;u->soundOwner=owner;Refresh(u);u->flags|=0x400;}
__forceinline int Mode(Unit*u){if(!u)return 0;return u->mode;}
__forceinline void Stamp(Unit*u,long long tick){D2_ASSERT(u);u->lastTick=tick;}
// 0x000000014038E180
int OBJECTS_OperateFunction08_Door(Context*c,int unused){long long tick=(long long)GetTickCount64();Unit*object=c->object;D2_ASSERT(object);if(tick<object->lastTick+500)return 0;switch(object->mode){case 6:if(!Key(c->game,c->player)){Sound(c->player,23,c->player);return 1;}case 0:ChangeMode(c->object,2);break;case 2:{Coord coords;Coords(object,&coords);if(!CheckSize(GetRoom(c->object),coords.x,coords.y,CachedX(c->object),CachedY(c->object),0x8180))ChangeMode(c->object,0);else if(CheckSize(GetRoom(c->object),coords.x,coords.y,CachedX(c->object),CachedY(c->object),0x8000))ChangeMode(c->object,4);if(!Mode(c->object))Block(c->object,GetRoom(c->object),coords.x,coords.y);break;}default:return 0;}Stamp(c->object,tick);return 1;}
