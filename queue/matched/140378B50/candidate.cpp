// Full primary SUnit861 PortalOwner + Dungeon543/718 + DrlgActivate391/415.
#include "D2Assert.h"
struct D2UnitStrc;struct D2ActiveRoomStrc;struct D2DrlgStrc;struct D2DrlgLevelStrc;
struct ObjectData{char gap0[0x24];int x,y;};
struct D2UnitStrc{char gap0[0x10];ObjectData*object;char gap18[0xD0];int ownerType;unsigned ownerId;};
struct D2ActiveRoomStrc{char gap0[0x80];int x,y,width,height;char gap90[0x20];D2ActiveRoomStrc*next;};
struct Act{char gap0[0x18];D2ActiveRoomStrc*room;char gap20[0x50];D2DrlgStrc*drlg;};
struct D2GameStrc{char gap0[0x106];unsigned char version;char gap107[0x89];Act**acts;};
struct D2DrlgRoomStrc{char gap0[0x50];unsigned flags;char gap54[4];D2ActiveRoomStrc*room;char gap60[0x14];int modernPresetKind;};
struct D2UnitStrc_14027D9A0;
unsigned char sub_000000014027D9A0(D2UnitStrc_14027D9A0*); // 0x14027D9A0
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x1402593D0
D2DrlgRoomStrc* sub_0000000140259190(unsigned char,int,int,D2DrlgStrc*,D2DrlgRoomStrc*,D2DrlgLevelStrc*); // 0x140259190
// Own caller's exact six-input flow establishes DRLG_GetRoomExFromCoordinates modern datasetfirst, all source slots retained.
void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char,D2DrlgRoomStrc*); // 0x1402FBA60
void sub_00000001402E9700(unsigned char,D2DrlgRoomStrc*); // 0x1402E9700
struct Room;
void DRLGACTIVATE_CreateRoom(unsigned char v,Room*r);   // 0x00000001402C8F10
void sub_000000014030ACA0(D2GameStrc*,D2ActiveRoomStrc*); // 0x14030ACA0
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
inline D2ActiveRoomStrc* FindRoom(Act*a,int x,int y){if(!a)return nullptr;for(auto r=a->room;r;r=r->next)if(x>=r->x&&x<r->x+r->width&&y>=r->y&&y<r->y+r->height)return r;return nullptr;}
// Full real InitializeRoomEx semantic block extracted by modern compiler into known ordinary2C8F10; opaque API, no preservation claims.
inline D2ActiveRoomStrc* StreamRoom(unsigned char v,Act*a,int x,int y){D2_ASSERT(a);auto r=sub_0000000140259190(v,x,y,a->drlg,nullptr,nullptr);if(!r)return nullptr;if(!(r->flags&0x1000000))DRLGROOMTILE_LoadDT1FilesForRoom(v,r);if(!(r->flags&0x2000000)&&r->modernPresetKind==2)sub_00000001402E9700(v,r);if(!(r->flags&0x100000))DRLGACTIVATE_CreateRoom(v, (Room*)r);return r->room;}
// 0x140378B50
D2UnitStrc* SUNIT_GetPortalOwner(D2GameStrc*g,D2UnitStrc*u){D2_ASSERT(u);int level=sub_000000014027D9A0(reinterpret_cast<D2UnitStrc_14027D9A0*>(u));int actIndex=DATATBLS_GetActFromLevel(g->version,level);int x=u->object->x;int y=u->object->y;auto act=g->acts[actIndex];if(!FindRoom(act,x,y)){auto room=StreamRoom(g->version,act,x,y);if(room)sub_000000014030ACA0(g,room);}return sub_00000001403772D0(g,u->ownerType,(int)u->ownerId);}
