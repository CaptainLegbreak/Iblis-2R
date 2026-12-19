#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc {D2ActiveRoomStrc** adjacent;char pad8[0x38];unsigned count;char pad44[0x64];D2UnitStrc* first;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct Client {char pad[0x2a8];D2UnitStrc* unit;};
struct Player {char pad[0xf0];Client* client;int ownerId;};
struct D2UnitStrc {int dwUnitType;char pad4[4];int dwUnitId;char padc[4];Player* player;char pad18[0x148];D2UnitStrc* next;};
// 0x000000014039F4B0
unsigned long long sub_000000014039F4B0(D2UnitStrc* source,int filter){unsigned long long count=0;auto room=UNITS_GetRoom(source);D2_ASSERT(room);auto rooms=room->adjacent;for(unsigned i=0;i<room->count;++i){auto adjacent=rooms[i];D2_ASSERT(adjacent);for(auto u=adjacent->first;u;u=u->next){if(u->dwUnitType==0){auto player=u->player;auto client=player->client;if(client&&client->unit==u&&(filter==-1||u->dwUnitId==filter)){int id=-1;if(source)id=source->dwUnitId;if(player->ownerId==id)++count;if(filter!=-1)return count;}}}}return count;}
