#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc{char gap[0x2230];D2UnitStrc*players[128],*monsters[128],*objects[128],*items[128],*missiles[128];};
struct PlayerData{char gap[0xA0];int portalId;};
struct D2UnitStrc{int type,classId,id;char gapC[4];PlayerData*data;char gap18[0x140];D2UnitStrc*next;};
struct RoomEx{char gap[0x50];unsigned flags;};struct D2ActiveRoomStrc{char gap[0x18];RoomEx*extra;};
__declspec(noinline)
static D2UnitStrc**Hash(int,D2GameStrc*,unsigned);
// Complete actual private generic hash body from exact38F2E0/377260, retainedall3inputs. Independentlycompared bystockmatcher.
// 0x14032BC10
static D2UnitStrc**Hash(int type,D2GameStrc*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
struct Owner_1401F79B0;
void sub_00000001401F79B0(Owner_1401F79B0*,int,int); // 0x1401F79B0
void sub_0000000140343CA0(D2GameStrc*,D2UnitStrc*); // 0x140343CA0
D2UnitStrc*SUNIT_GetPortalOwner(D2GameStrc*,D2UnitStrc*); // 0x14032D460
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct Game_1403C2B40;
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
inline PlayerData*Player(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==0);return u->data;}
inline D2UnitStrc*Server(D2GameStrc*g,int type,int id){D2_ASSERT(g);auto bucket=Hash(type,g,(unsigned)id);if(!bucket)return nullptr;for(auto unit=*bucket;unit;unit=unit->next)if(unit->id==id)return unit;return nullptr;}
inline void Toggle(D2ActiveRoomStrc*r){if(r)r->extra->flags&=~0x400000u;}
// FullprimaryPlayer.cpp608 RemoveTownPortal +exact38F2E0 sourcecaller. Actual PlayerDataA0/Unitnext158/RoomExflag50 are establishedcurrentviews. Existing portal/event/delete/remove APIsopaque; no networking/dependencybodywork.
// 0x1402C6DA0
void sub_00000001402C6DA0(D2GameStrc*g,D2UnitStrc*player){D2_ASSERT(player);auto data=Player(player);D2_ASSERT(data);auto portal=Server(g,2,data->portalId);if(!portal||portal->classId!=59)return;sub_0000000140343CA0(g,portal);auto owner=SUNIT_GetPortalOwner(g,portal);auto room=UNITS_GetRoom(portal);if(room)sub_00000001401F79B0(reinterpret_cast<Owner_1401F79B0*>(room),2,portal?portal->id:-1);Remove((D2GameStrc*)(reinterpret_cast<Game_1403C2B40*>(g)), portal);Toggle(room);if(!owner)return;sub_0000000140343CA0(g,owner);auto ownerRoom=UNITS_GetRoom(owner);if(ownerRoom)sub_00000001401F79B0(reinterpret_cast<Owner_1401F79B0*>(ownerRoom),2,owner?owner->id:-1);Remove((D2GameStrc*)(reinterpret_cast<Game_1403C2B40*>(g)), owner);Toggle(ownerRoom);}

