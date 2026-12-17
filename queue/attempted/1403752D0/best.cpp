#include "D2Assert.h"
#include <string.h>
struct Game_14041B130;struct Inventory;struct Target_14035EB80;
void sub_000000014035FA10(Target_14035EB80*); // 0x14035FA10
void sub_0000000140392C20(Game_14041B130*,Inventory*); // 0x140392C20
void sub_0000000140284FD0(Inventory*); // 0x140284FD0
struct StringRange_14035EB80{const char*pBegin,*pEnd;};struct IEventSink_14035EB80{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x141A04A30
#pragma pack(push,1)
struct Packet{unsigned char command,kind;int id;};
#pragma pack(pop)
struct PlayerData{char prefix[0xf0];Target_14035EB80*target;int id,type;unsigned char mode;char gap101[7];Inventory*inventory;};
struct Player{unsigned type;char gap4[12];PlayerData*data;};struct Unit{unsigned reserved,type,id;};
// non-original ordinary setter boundary over the same observed fields; no additional stores.
inline void SetInfo(PlayerData*data,int type,int id,unsigned char mode){data->type=type;data->id=id;data->mode=mode;}
// 0x1403752D0
void sub_00000001403752D0(Game_14041B130*game,Unit*unit,Player*player,unsigned char mode){D2_ASSERT(player);D2_ASSERT(player->type==0);auto data=player->data;if((unsigned char)(data->mode-2)<=1){Packet packet;packet.command=0x92;packet.kind=1;packet.id=data->id;auto target=data->target;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range{reinterpret_cast<char*>(&packet),reinterpret_cast<char*>(&packet)+sizeof packet};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(*reinterpret_cast<int*>(target),&range);}}if(data->inventory)sub_0000000140392C20(game,data->inventory);auto inventory=data->inventory;data->inventory=nullptr;if(inventory)sub_0000000140284FD0(inventory);if(mode&&unit)SetInfo(data,unit->type,unit->id,mode);else SetInfo(data,-1,-1,mode);}

