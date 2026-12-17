
## 2r-lanes0709-esk (esk), 2026-12-16 22:14:03

Actual Codex D2ClientStrc::PARTYSCREEN_SendEventUpdateToClient005A5690. Own guarded original-image table read pins all11 switch labels andfull34-byte wireextent, no bytes/data committed. Best284B32diff prefixinitialization scheduling only; all5 switchcase blocks/113B common send tail and44B compiler jump table are EQUAL (see scratchreceipt). Native snapshots eventintoEAX/storesAL beforeDEC; ours DECthenstoreR8B. Wholepacket clear yieldsMOVDQU likeoriginal but288B, text-only clear givesMOVUPS onebyte shorter cancellingeventstoreextra andmatches blockaddresses. Byte/int normalization, switchfield vslocal, naturalpacket ctor variedprefix butnoexact. ClassicSenderstrlenassert couldnotfoldinTU; local sender explicitlyspecializedtothis fullyzeroedtext packet, assertion istrue for everydefinedcallerinput; fullsource notes thatnon-originalsender model. No volatilecast fromoldCodex adopted, no padding/emit data/artificial uses. Toolbest32sourcebelow.

```cpp
#include <cstring>
struct StringRange_14035EB80 {const char* pBegin;const char* pEnd;};
struct IEventSink_14035EB80 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 {int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
// D2R wire extent34B; header/parameter fields follow the classic packet5A layout.
struct Packet5A {unsigned char header,type,color;unsigned param;unsigned char event;char text[26];};
#pragma pack(pop)
// Non-original fixed-empty-text sender model of this caller's inlined D2R transport path.
// The classic length assertion is true for the fully cleared text field here.
inline void Send(Target_14035EB80* client,const Packet5A* packet){Packet5A copy=*packet;if(client){sub_000000014035FA10(client);StringRange_14035EB80 range{reinterpret_cast<const char*>(&copy),reinterpret_cast<const char*>(&copy)+sizeof(copy)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(client->nId,&range);}}
// Actual Codex D2ClientStrc::PARTYSCREEN_SendEventUpdateToClient005A5690.
// 0x0000000140415D50
void sub_0000000140415D50(Target_14035EB80* client,int guid,unsigned char type) {
 const int event=type;
 Packet5A packet;packet.event=static_cast<unsigned char>(event);
 std::memset(packet.text,0,sizeof(packet.text));
 packet.param=guid;packet.header=0x5a;packet.type=7;packet.color=3;
 switch(event){case 1:case 2:packet.color=4;break;case 3:packet.color=8;break;case 4:packet.color=0;break;case 5:case 7:case 8:packet.color=2;break;case 6:case 9:case 10:case 11:packet.color=9;break;}
 Send(client,&packet);
}

```
