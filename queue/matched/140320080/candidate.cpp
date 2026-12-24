#include <cstring>
struct StringRange_140313930 {const char* pBegin;const char* pEnd;};
struct IEventSink_140313930 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 {int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct Player {char pad[0xf0];Target_140313930* client;};
struct Unit {int type;int classId;int id;int fieldC;Player* player;};
#pragma pack(push,1)
struct Message {unsigned char menu,pad;unsigned short stringId;};
struct MessageList {unsigned char count,pad;Message messages[8];};
struct Packet27 {unsigned char header,type;int unitId;MessageList list;};
#pragma pack(pop)
inline Target_140313930* Client(Unit* unit){if(unit && unit->type==0)return unit->player->client;return nullptr;}
inline int Id(Unit* unit){if(!unit)return -1;return unit->id;}
inline void Send(Target_140313930* client,const Packet27* packet){Packet27 copy=*packet;if(client){sub_00000001403147B0(client);StringRange_140313930 range{reinterpret_cast<const char*>(&copy),reinterpret_cast<const char*>(&copy)+sizeof(copy)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId,&range);}}
// Actual Codex QUESTS_SendScrollMessage005456A0. D2R clears the34-byte message list before filling the Codex fields.
// 0x0000000140320080
void sub_0000000140320080(void* unused,Unit* player,Unit* unit,unsigned short message) {
 auto client=Client(player);
 Packet27 packet;packet.header=0x27;packet.unitId=Id(unit);packet.type=2;
 std::memset(&packet.list,0,sizeof(packet.list));
 packet.list.messages[0].menu=0;packet.list.messages[0].stringId=message;packet.list.count=1;
 Send(client,&packet);
}
