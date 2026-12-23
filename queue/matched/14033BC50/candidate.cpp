struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_000000014035FA10(Target_14035EB80* pTarget); // 0x000000014035FA10
#include "D2Assert.h"
struct PlayerData {char pad00[0xf0];Target_14035EB80* client;};
struct Unit {int type;char pad04[4];unsigned id;char pad0C[4];PlayerData* player;};
inline Target_14035EB80* GetClient(Unit* unit){if(!unit||unit->type!=0)return nullptr;return unit->player->client;}
inline unsigned Id(Unit* unit){if(!unit)return -1;return unit->id;}
void sub_000000014035A930(Target_14035EB80*target,unsigned short id,unsigned value,unsigned short a);   // 0x000000014035A930
#pragma pack(push,1)
struct Packet20 {unsigned char header;unsigned short stat,zero;unsigned id;int value;};
#pragma pack(pop)
// 0x000000014033BC50
void sub_000000014033BC50(Unit* source,unsigned short stat,int value,Unit* target,unsigned short arg5){auto client=GetClient(target);D2_ASSERT(client);if(source==target){sub_000000014035A930(client, stat, value, arg5);}else{Packet20 packet;packet.id=Id(source);packet.header=0x20;packet.zero=0;packet.stat=stat;packet.value=value;sub_000000014035FA10(client);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(client->nId,&range);}}
