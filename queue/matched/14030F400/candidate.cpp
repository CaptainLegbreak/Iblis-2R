#include "D2Assert.h"
struct Target_140313930{int nId;char pad4[0x2e4];unsigned char index;};
struct StringRange_140313930{const char*pBegin,*pEnd;};
struct IEventSink_140313930{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct Packet{unsigned char header,id;int value;unsigned short first,second;unsigned char flags;};
#pragma pack(pop)
// 0x000000014030F400
void sub_000000014030F400(Target_140313930*target,void*,unsigned char id,int value,unsigned short first,unsigned short second,int flagA,int flagB){Packet packet;packet.first=first;packet.second=second;packet.flags=0;if(flagA)packet.flags|=1;packet.header=0x15;packet.id=id;packet.value=value;if(flagB)packet.flags|=2;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
