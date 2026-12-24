#include <intrin.h>
#include "D2Assert.h"
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;};
struct Target_140313930 {int nId;};
struct StringRange_140313930{const char*pBegin,*pEnd;};
struct IEventSink_140313930{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct PacketObject{unsigned char header;int id;};
struct PacketUnit{unsigned char header,type;int id;};
#pragma pack(pop)
template<class T>inline void Send(Target_140313930*t,T&packet){if(t){sub_00000001403147B0(t);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(t->nId,&range);}}
// 0x000000014036E8E0
void sub_000000014036E8E0(D2UnitStrc*u,Target_140313930*t){D2_ASSERT(u);int unitType=u->dwUnitType;if(unitType==3){
// non-original: zero-code boundary prevents merging packet-specific unit-id reads.
_ReadWriteBarrier();PacketObject p;p.id=u->dwUnitId;p.header=0x86;Send(t,p);}else{int id=u->dwUnitId;unsigned char type=static_cast<unsigned char>(unitType);D2_ASSERT(type!=3);PacketUnit p;p.header=10;p.type=type;p.id=id;Send(t,p);}}
