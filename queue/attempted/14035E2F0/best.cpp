struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_000000014035FA10(Target_14035EB80* pTarget); // 0x000000014035FA10
#include <cstring>
struct Payload {char data[0x60];};
struct PayloadRef {const Payload* pData;};
#pragma pack(push,1)
struct Packet28 {unsigned char nHeader,nType;unsigned nId;unsigned char nZero;Payload payload;};
#pragma pack(pop)
// 0x000000014035E2F0
void sub_000000014035E2F0(Target_14035EB80* target,void*,unsigned char type,unsigned id,PayloadRef* payload){Packet28 packet;packet.nHeader=0x28;packet.nType=type;packet.nId=id;packet.nZero=0;packet.payload=*payload->pData;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
