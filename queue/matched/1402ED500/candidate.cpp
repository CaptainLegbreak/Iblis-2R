#include "D2Assert.h"
struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct Record {int value;char pad4[4];float number;char padC[0x28];unsigned char state;};
struct Holder {char pad[8];Record* record;};
#pragma pack(push,1)
struct Packet {unsigned char header;int value,number;unsigned char state;};
#pragma pack(pop)
// 0x00000001402ED500
void sub_00000001402ED500(Holder* holder,Target_140313930* target){D2_ASSERT(holder);auto record=holder->record;D2_ASSERT(record);Packet packet;packet.value=record->value;packet.header=0x53;packet.number=static_cast<int>(record->number);packet.state=record->state;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
