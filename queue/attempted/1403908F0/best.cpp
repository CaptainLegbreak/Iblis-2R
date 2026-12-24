#include "D2Assert.h"
extern "C" void*memset(void*,int,unsigned long long);
struct Unit;struct Room;struct Seed;
struct Point{int x,y;};struct SmallPoint{unsigned short x,y;};
struct ItemPosition{int mode,page;SmallPoint point;int body;};
struct Inventory{unsigned stamp;char pad4[0x3C];Unit*cursor;};
struct ItemData{char pad0[0x54];unsigned char body,page;char pad56[6];unsigned char previousPage;};
struct DynamicPath{unsigned short pad0,x,pad4,y;};struct StaticPath{char pad[0x10];Point point;};
struct Unit{int type,classId,id,mode;ItemData*data;char pad18[0x20];union{DynamicPath*path;StaticPath*fixed;};char pad40[0xE4];unsigned flags;};
struct Game{char pad0[0x124];int expansion;unsigned short itemFormat;};
struct Drop{Unit*unit;Seed*seed;Game*game;int level;char pad1C[4];int id,spawn,x,y;Room*room;unsigned short initFlags,format;int force,quality,quantity,minDur,maxDur,index;unsigned flags1,seed0,seed1;unsigned char ear;char pad61[7];char name[61];char padA5[0x1B];unsigned flags2;};
static_assert(sizeof(Drop)==0xC8,"actual drop record");
Inventory*InventoryOf(Unit*); // 0x0000000140236970
Room*UNITS_GetRoom(Unit*); // 0x0000000140237CA0
Room*COLLISION_GetRoomBySubTileCoordinates(Room*,int,int); // 0x0000000140255D60
Room*FreeCoordinatesImpl(Room*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
// iblis: differs equivalent source-known ItemPosition and Unit pointer projections, full8 canonical transaction inputs retained.
bool Transaction(Unit*,void*,ItemPosition*,void*,int*,unsigned long long,unsigned long long,bool); // 0x00000001402D8700
Unit*Create(Game*,Drop*,int); // 0x00000001402E2660
// iblis: differs equivalent actual Game/Unit prefixes; full3 CreateItemEx interface unchanged.
int ItemLevel(Unit*,int); // 0x00000001402E43E0
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
void Refresh(Unit*); // 0x0000000140262540
struct Game_1403C2B40;struct D2UnitStrc;
void Remove(Game_1403C2B40*,D2UnitStrc*); // 0x00000001402E4020
// iblis: differs equivalent source-known gameplay prefixes; canonical9 opaque notification slots/Point4 byvalue retained, no sender implementation.
void Notify(Game*,Unit*,Unit*,int,int,int,int,int,SmallPoint); // 0x0000000140347120
inline void Coords(Unit*u,Point*out){switch(u->type){case 2:case 4:case 5:*out=u->fixed->point;return;default:if(u->path){out->x=u->path->x;out->y=u->path->y;}else{out->x=0;out->y=0;}return;}}
inline void PlayerCoords(Unit*u,Point*out){D2_ASSERT(u);Coords(u,out);}
inline int Page(Unit*u){if(u->type==4){auto d=u->data;if(d)return d->page;}return 255;}
inline int Body(Unit*u){if(u->type==4){auto d=u->data;if(d)return d->body;}return 0;}
inline void Previous(Unit*u,unsigned char page){if(u->type==4){auto d=u->data;if(d)d->previousPage=page;}}
// Complete primary ObjMode.cpp1622..1672, independently identified via validatedGem shrine parent3E9280 and fullprimary child calls. Modern argumentorder Game,Player,itemId,oldItem and remove-before-create transaction retained. Notification9 stays opaque; no packet construction. Correct source DWORD flags2C0 and natural tailpadding give C8.
// 0x00000001403908F0
int OBJMODE_DropShrineGem(Game*g,Unit*player,int itemId,Unit*oldItem){
 int result=0;Point coords;PlayerCoords(player,&coords);Room*room=UNITS_GetRoom(player);int size=g->expansion?3:1;
 Point candidate{coords.x+2,coords.y+3};Point search;if(COLLISION_GetRoomBySubTileCoordinates(room,candidate.x,candidate.y))search=candidate;else search=coords;
 room=FreeCoordinatesImpl(room,&search,&coords,size,0x3E01,0x801,1,50,1);
 if(room){
  if(oldItem){auto inv=InventoryOf(player);if(inv&&inv->stamp==0x01020304&&inv->cursor)return 0;
   const int type=oldItem->type;int id=oldItem->id;ItemPosition pos;pos.mode=oldItem->mode;pos.page=Page(oldItem);Point oldCoords;Coords(oldItem,&oldCoords);pos.point.x=(unsigned short)oldCoords.x;pos.point.y=(unsigned short)oldCoords.y;pos.body=Body(oldItem);
   if(pos.mode!=0||pos.page!=0)return 0;
   if(!Transaction(player,nullptr,&pos,nullptr,&id,0,1,false))return 0;
   Previous(oldItem,(unsigned char)pos.page);Notify(g,player,oldItem,0x20,4,pos.mode,pos.page,pos.body,pos.point);Previous(oldItem,0);
   Remove(reinterpret_cast<Game_1403C2B40*>(g),reinterpret_cast<D2UnitStrc*>(oldItem));
  }
  Drop drop;memset(&drop,0,sizeof(drop));drop.unit=nullptr;drop.seed=nullptr;drop.format=g->itemFormat;drop.id=itemId;drop.x=coords.x;drop.game=g;drop.spawn=3;drop.y=coords.y;drop.room=room;drop.initFlags=1;drop.quality=2;drop.level=ItemLevel(player,0);
  Unit*created=Create(g,&drop,0);SetStat(created,0x46,1,0);Refresh(created);if(created)created->flags|=1;result=1;
 }
 return result;
}
