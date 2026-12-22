// iblis: std:c++17
#include "D2Assert.h"
struct Client{char a[0x2E8];unsigned char act;};struct PlayerData{char a[0xF0];Client*client;};struct D2ActiveRoomStrc;struct Level{char a[0x1F8];int id;};struct DrlgRoom{char a[0x90];Level*level;};struct D2ActiveRoomStrc{char a[0x18];DrlgRoom*data;};
struct D2UnitStrc{int type,cls;char a8[8];PlayerData*data;char a18[0x160];int cachedType,cachedClass,sizeX,sizeY;};
struct Act;struct Game{char a[0x106];unsigned char version;char a107[0x89];Act**acts;};
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int sub_000000014027E550(D2UnitStrc*); // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc*); // 0x000000014027E600
void sub_00000001403750F0(Game*,D2UnitStrc*,int,int); // 0x00000001403750F0
void sub_0000000140337C30(Game*,Client*,int,int); // 0x0000000140337C30
D2ActiveRoomStrc*sub_000000014023C720(unsigned char,Act*,int,int,int*,int*,int); // 0x000000014023C720
void Teleport(Game*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,int); // 0x000000014037A5F0
// All known ordinary FindSpawn/act-change/NPC-update/teleport APIs remain opaque; no backend or networking implementation reconstructed.
inline unsigned char Version(Game*g){D2_ASSERT(g);return g->version;}
inline Client*GetClient(D2UnitStrc*u){if(!u||u->type!=0)return nullptr;return u->data->client;}
inline int Size(D2UnitStrc*u){if(u->cachedType!=u->type||u->cachedClass!=u->cls){u->cachedType=u->type;u->cachedClass=u->cls;u->sizeX=sub_000000014027E550(u);u->sizeY=sub_000000014027E600(u);}return u->sizeX;}
// Completeprimary GAME/Level.cpp443 LEVEL_WarpUnit, independentlyexact34DF00 PlayerChangeAct and391320 callers. Modern pointer-array acts190 and sizecache178..184 retained; all4inputs.
// 0x0000000140338100
void sub_0000000140338100(Game*g,D2UnitStrc*u,int destination,int tile){const unsigned char act=DATATBLS_GetActFromLevel(Version(g),destination);auto client=GetClient(u);D2_ASSERT(client);int source=0;auto room=UNITS_GetRoom(u);if(room)source=room->data->level->id;if(act!=client->act){sub_00000001403750F0(g,u,source,destination);sub_0000000140337C30(g,client,destination,tile);return;}int x,y;auto spawn=sub_000000014023C720(g->version,g->acts[act],destination,tile,&x,&y,Size(u));if(spawn)Teleport(g,u,spawn,x,y,0,0);}
