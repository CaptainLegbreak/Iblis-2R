#include "D2Assert.h"
#include <string.h>
struct D2GameStrc;struct Inventory;struct Target_140313930;
void sub_00000001403147B0(Target_140313930*); // 0x1403147B0
void sub_00000001403479A0(D2GameStrc*,Inventory*); // 0x1403479A0
void sub_000000014023DFE0(Inventory*); // 0x14023DFE0
struct StringRange_140313930{const char*pBegin,*pEnd;};struct IEventSink_140313930{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x141915830
#pragma pack(push,1)
struct Packet{unsigned char command,kind;int id;};
#pragma pack(pop)
struct PlayerData{char prefix[0xf0];Target_140313930*target;int id,type;unsigned char mode;char gap101[7];Inventory*inventory;};
struct Player{unsigned type;char gap4[12];PlayerData*data;};struct Unit{unsigned reserved,type,id;};
// Ends a player's trade state: tells the client (packet 0x92) when the mode was 2 or 3, frees the trade inventory,
// and records the new mode with the npc's type and id (-1 for none).
// 0x140329E80
void sub_0000000140329E80(D2GameStrc*game,Unit*unit,Player*player,unsigned char mode){D2_ASSERT(player);D2_ASSERT(player->type==0);auto data=player->data;if((unsigned char)(data->mode-2)<=1){Packet packet;packet.command=0x92;packet.kind=1;packet.id=data->id;auto target=data->target;if(target){sub_00000001403147B0(target);StringRange_140313930 range{reinterpret_cast<char*>(&packet),reinterpret_cast<char*>(&packet)+sizeof packet};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(*reinterpret_cast<int*>(target),&range);}}if(data->inventory)sub_00000001403479A0(game,data->inventory);auto inventory=data->inventory;data->inventory=nullptr;if(inventory)sub_000000014023DFE0(inventory);unsigned id;if(mode&&unit){data->type=unit->type;id=unit->id;}else{id=0xFFFFFFFF;data->type=-1;}data->id=id;data->mode=mode;}

