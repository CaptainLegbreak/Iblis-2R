#include "D2Assert.h"
struct Unit {int type;int id;char pad08[0x158];Unit* next;};
struct Room {Room** adjacent;char pad08[0x38];int count;char pad44[0x64];Unit* first;};
inline Unit* First(Room* r){D2_ASSERT(r);return r->first;}
inline Unit* Next(Unit* u){D2_ASSERT(u);return u->next;}
inline int Type(Unit* u){if(!u)return 6;return u->type;}
inline int Id(Unit* u){if(!u)return -1;return u->id;}
// 0x0000000140295C90
Unit* sub_0000000140295C90(Room* room,int type,int id){D2_ASSERT(room);auto rooms=room->adjacent;int count=room->count;for(int i=0;i<count;++i,++rooms){for(Unit* u=First(*rooms);u;u=Next(u)){if(Type(u)==type&&Id(u)==id)return u;}}return nullptr;}
