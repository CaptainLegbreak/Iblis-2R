struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_00000001403147B0(Target_140313930* pTarget); // 0x00000001403147B0
#include <cstring>
struct Payload {char data[0x60];};
struct PayloadRef {const Payload* pData;};
#pragma pack(push,1)
struct Packet28 {unsigned char nHeader,nType;unsigned nId;unsigned char nZero;Payload payload;};
#pragma pack(pop)
// 0x00000001403130A0
void sub_00000001403130A0(Target_140313930* target,void*,unsigned char type,unsigned id,PayloadRef* payload){Packet28 packet;packet.nHeader=0x28;packet.nType=type;packet.nId=id;packet.nZero=0;packet.payload=*payload->pData;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
