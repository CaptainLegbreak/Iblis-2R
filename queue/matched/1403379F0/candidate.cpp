#include "D2Assert.h"
struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct Record {int value;char pad4[4];float number;char padC[0x28];unsigned char state;};
struct Holder {char pad[8];Record* record;};
#pragma pack(push,1)
struct Packet {unsigned char header;int value,number;unsigned char state;};
#pragma pack(pop)
// 0x00000001403379F0
void sub_00000001403379F0(Holder* holder,Target_14035EB80* target){D2_ASSERT(holder);auto record=holder->record;D2_ASSERT(record);Packet packet;packet.value=record->value;packet.header=0x53;packet.number=static_cast<int>(record->number);packet.state=record->state;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
