#include <intrin.h>
#include "D2Assert.h"
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;};
struct Target_14035EB80 {int nId;};
struct StringRange_14035EB80{const char*pBegin,*pEnd;};
struct IEventSink_14035EB80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct PacketObject{unsigned char header;int id;};
struct PacketUnit{unsigned char header,type;int id;};
#pragma pack(pop)
template<class T>inline void Send(Target_14035EB80*t,T&packet){if(t){sub_000000014035FA10(t);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(t->nId,&range);}}
// 0x00000001403BA610
void sub_00000001403BA610(D2UnitStrc*u,Target_14035EB80*t){D2_ASSERT(u);int unitType=u->dwUnitType;if(unitType==3){
// non-original: zero-code boundary prevents merging packet-specific unit-id reads.
_ReadWriteBarrier();PacketObject p;p.id=u->dwUnitId;p.header=0x86;Send(t,p);}else{int id=u->dwUnitId;unsigned char type=static_cast<unsigned char>(unitType);D2_ASSERT(type!=3);PacketUnit p;p.header=10;p.type=type;p.id=id;Send(t,p);}}
