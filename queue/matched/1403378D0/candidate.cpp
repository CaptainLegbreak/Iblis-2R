#include "D2Assert.h"
struct Record{char pad[0x10];unsigned short id;};
struct Source{char pad[0x12c];int first,second;char pad134[0x5c];Record**records;};
struct Target_14035EB80{int nId;char pad4[0x2e4];unsigned char index;};
struct StringRange_14035EB80{const char*pBegin,*pEnd;};
struct IEventSink_14035EB80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet{unsigned char header,index;int first;unsigned short id;int second;};
#pragma pack(pop)
// 0x00000001403378D0
void sub_00000001403378D0(Source*source,Target_14035EB80*target){D2_ASSERT(source);D2_ASSERT(target);auto index=target->index;auto record=source->records[index];D2_ASSERT(record);Packet packet;packet.first=source->first;packet.second=source->second;packet.id=record->id;packet.header=3;packet.index=index;sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}
