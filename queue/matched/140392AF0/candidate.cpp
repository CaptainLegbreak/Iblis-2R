#include "D2Assert.h"
struct D2ActiveRoomStrc{D2ActiveRoomStrc**adjacent;char pad8[0x38];unsigned count;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;int dwUnitId;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct StringRange_14035EB80{const char*pBegin,*pEnd;};struct IEventSink_14035EB80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
struct Target_14035EB80{int nId;char pad4[0x2ec];D2ActiveRoomStrc*room;char pad2F8[0x360];Target_14035EB80*next;};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct Owner{char pad[0x138];Target_14035EB80*clients;};
#pragma pack(push,1)
struct Packet{unsigned char header,type;int id;};
#pragma pack(pop)
// non-original: explicit nullable unit-accessor boundaries model the inlined value queries.
inline unsigned UnitId(D2UnitStrc*u){if(!u)return ~0u;return static_cast<unsigned>(u->dwUnitId);}
inline int UnitType(D2UnitStrc*u){return u?u->dwUnitType:6;}
inline void Send(Target_14035EB80*client,D2UnitStrc*unit){unsigned id=UnitId(unit);int type=UnitType(unit);D2_ASSERT(static_cast<unsigned char>(type)!=3);Packet packet;packet.id=id;packet.header=10;packet.type=static_cast<unsigned char>(type);sub_000000014035FA10(client);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(client->nId,&range);}
// 0x0000000140392AF0
void sub_0000000140392AF0(Owner*owner,D2UnitStrc*unit){auto client=owner->clients;if(client){auto next=client->next;for(;;){D2ActiveRoomStrc**first=nullptr;unsigned count=0;auto room=client->room;if(room){count=room->count;first=room->adjacent;}auto end=first+count;for(auto p=first;p!=end;++p){auto candidate=*p;auto unitRoom=UNITS_GetRoom(unit);if(candidate==unitRoom){Send(client,unit);break;}}client=next;if(!client)break;next=client->next;}}}
