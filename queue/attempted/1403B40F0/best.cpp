#include "D2Assert.h"
// Complete ordinary portal creation source: Codex Skills.cpp2857..2935. Modern ABI includes dataset and allocator context.
struct D2UnitStrc;struct Act;struct Room;
struct Game{char p[0x106];unsigned char version;char p2[0x89];Act** acts;};
struct ObjectData{char p[8];unsigned char interact,portal;};
struct D2UnitStrc{int type,cls;unsigned id;char p[4];ObjectData* data;};
struct Level{char p[0x1F8];int id;};struct RoomEx{char p[0x90];Level* level;};struct Room{char p[0x18];RoomEx* ex;};
struct Point{int x,y;};
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
Room* sub_000000014023C720(unsigned char,Act*,int,int,int*,int*,int); // 0x000000014023C720
void sub_000000014030ACA0(Game*,Room*); // 0x000000014030ACA0
// iblis: differs equivalent source-local partial game/room pointer views.
Room* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// iblis: differs equivalent partial unit/room pointer views, actual ABI unchanged.
void sub_000000014023CB20(Room*,int,unsigned); // 0x000000014023CB20
// iblis: differs equivalent source-local room pointer view, int/unsigned physical words.
void sub_00000001403757F0(Game*,D2UnitStrc*); // 0x00000001403757F0
int sub_000000014036B7F0(Game*,Point*,int,Room**); // 0x000000014036B7F0
Room* sub_000000014029DA80(Room*,int,int); // 0x000000014029DA80
// iblis: differs equivalent source-local room pointer view.
Room* sub_00000001402ACDB0(Room*,Point*,void*,int,unsigned,unsigned,int,int,int); // 0x00000001402ACDB0
D2UnitStrc* sub_00000001403767C0(int,int,int,int,Game*,Room*,unsigned short,int,int,void*); // 0x00000001403767C0
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs equivalent partial unit pointer view.
void sub_00000001403789C0(D2UnitStrc*,D2UnitStrc*); // 0x00000001403789C0
void sub_0000000140281150(D2UnitStrc*,D2UnitStrc*); // 0x0000000140281150
// iblis: differs source-local unit pointers retain identical physical ABI; known ordinary owner-assignment helper remains opaque.
inline int LevelId(Room* r){if(r)return r->ex->level->id;return 0;}
inline unsigned char PortalFlags(D2UnitStrc* u){D2_ASSERT(u);D2_ASSERT(u->type==2);return u->data->portal;}
inline void PortalFlags(D2UnitStrc* u,unsigned char f){D2_ASSERT(u);D2_ASSERT(u->type==2);u->data->portal=f;}
inline void Interact(D2UnitStrc* u,unsigned char f){D2_ASSERT(u);D2_ASSERT(u->type==2);u->data->interact=f;}
// The complete source genuinely does not use its second formal; it is retained without a fabricated read.
// 0x00000001403B40F0
D2UnitStrc* sub_00000001403B40F0(Game* game,D2UnitStrc* unused,D2UnitStrc* portal,int destination,int source){
 const unsigned char act=sub_00000001402593D0(game->version,destination);
 int x,y;Room* room=sub_000000014023C720(game->version,game->acts[act],destination,11,&x,&y,3);auto destinationRoom=room;
 sub_000000014030ACA0(game,room);
 if(!room){sub_000000014023CB20(UNITS_GetRoom(portal),2,portal?portal->id:-1);sub_00000001403757F0(game,portal);return nullptr;}
 Point coords;coords.x=x;coords.y=y;
 if(sub_000000014036B7F0(game,&coords,source,&room))room=sub_000000014029DA80(room,coords.x,coords.y);
 if(!room){room=destinationRoom;coords.x=x;coords.y=y;}
 room=sub_00000001402ACDB0(room,&coords,nullptr,3,0xBE11,0xBE11,0,50,5);
 if(!room){room=sub_000000014023C720(game->version,game->acts[act],destination,11,&x,&y,3);if(!room){room=destinationRoom;D2_ASSERT(destinationRoom);}}
 x=coords.x;y=coords.y;
 auto link=sub_00000001403767C0(2,portal?portal->cls:-1,coords.x,coords.y,game,room,1,2,0,nullptr);
 if(!link){sub_000000014023CB20(UNITS_GetRoom(portal),2,portal?portal->id:-1);sub_00000001403757F0(game,portal);return nullptr;}
 int local=LevelId(UNITS_GetRoom(portal));D2_ASSERT(local<=255);
 Interact(link,(unsigned char)local);const unsigned char flags=PortalFlags(link)|3;PortalFlags(link,flags);
 sub_000000014027F320(link,2);sub_00000001403789C0(portal,link);sub_0000000140281150(portal,link);sub_0000000140281150(link,portal);return link;
}
