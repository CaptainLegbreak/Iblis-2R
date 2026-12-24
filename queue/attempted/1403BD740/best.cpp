#include <cstring>
struct StringRange_140313930 {const char* pBegin;const char* pEnd;};
struct IEventSink_140313930 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 {int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
// D2R wire extent34B; header/parameter fields follow the classic packet5A layout.
struct Packet5A {unsigned char header,type,color;unsigned param;unsigned char event;char text[26];};
#pragma pack(pop)
// Non-original fixed-empty-text sender model of this caller's inlined D2R transport path.
// The classic length assertion is true for the fully cleared text field here.
inline void Send(Target_140313930* client,const Packet5A* packet){Packet5A copy=*packet;if(client){sub_00000001403147B0(client);StringRange_140313930 range{reinterpret_cast<const char*>(&copy),reinterpret_cast<const char*>(&copy)+sizeof(copy)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId,&range);}}
// Actual Codex D2ClientStrc::PARTYSCREEN_SendEventUpdateToClient005A5690.
// 0x00000001403BD740
void sub_00000001403BD740(Target_140313930* client,int guid,unsigned char type) {
 const int event=type;
 Packet5A packet;packet.event=static_cast<unsigned char>(event);
 std::memset(packet.text,0,sizeof(packet.text));
 packet.param=guid;packet.header=0x5a;packet.type=7;packet.color=3;
 switch(event){case 1:case 2:packet.color=4;break;case 3:packet.color=8;break;case 4:packet.color=0;break;case 5:case 7:case 8:packet.color=2;break;case 6:case 9:case 10:case 11:packet.color=9;break;}
 Send(client,&packet);
}
