struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_00000001403147B0(Target_140313930* pTarget); // 0x00000001403147B0
#include "D2Assert.h"
struct PlayerData {char pad00[0xf0];Target_140313930* client;};
struct Unit {int type;char pad04[4];unsigned id;char pad0C[4];PlayerData* player;};
inline Target_140313930* GetClient(Unit* unit){if(!unit||unit->type!=0)return nullptr;return unit->player->client;}
inline unsigned Id(Unit* unit){if(!unit)return -1;return unit->id;}
void sub_000000014030F6E0(Target_140313930*target,unsigned short id,unsigned value,unsigned short a);   // 0x000000014030F6E0
#pragma pack(push,1)
struct Packet20 {unsigned char header;unsigned short stat,zero;unsigned id;int value;};
#pragma pack(pop)
// 0x00000001402F1020
void sub_00000001402F1020(Unit* source,unsigned short stat,int value,Unit* target,unsigned short arg5){auto client=GetClient(target);D2_ASSERT(client);if(source==target){sub_000000014030F6E0(client, stat, value, arg5);}else{Packet20 packet;packet.id=Id(source);packet.header=0x20;packet.zero=0;packet.stat=stat;packet.value=value;sub_00000001403147B0(client);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId,&range);}}
