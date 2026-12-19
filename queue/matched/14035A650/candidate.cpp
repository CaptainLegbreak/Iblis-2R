#include "D2Assert.h"
struct Target_14035EB80{int nId;char pad4[0x2e4];unsigned char index;};
struct StringRange_14035EB80{const char*pBegin,*pEnd;};
struct IEventSink_14035EB80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet{unsigned char header,id;int value;unsigned short first,second;unsigned char flags;};
#pragma pack(pop)
// 0x000000014035A650
void sub_000000014035A650(Target_14035EB80*target,void*,unsigned char id,int value,unsigned short first,unsigned short second,int flagA,int flagB){Packet packet;packet.first=first;packet.second=second;packet.flags=0;if(flagA)packet.flags|=1;packet.header=0x15;packet.id=id;packet.value=value;if(flagB)packet.flags|=2;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
