#include "D2Assert.h"
#pragma pack(push,1)
struct Packet{unsigned char prefix[5],type,mode;int id;unsigned char extra;};
#pragma pack(pop)
struct Event{unsigned mode,zero4;int id;unsigned zeroC;unsigned long long extra,type,zero20;unsigned kind,tail[3];Event():zero4(0),zeroC(0),type(2),zero20(0),tail{0,0,0}{}};
struct D2UnitStrc;
struct EventArgs_1400CCE90;
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90
// non-original: selected kind publication retains observed DWORD width separately from the zeroed three-word payload.
// Inferred packed packet dispatch.56B event layout and three-word trailing payload follow initialized native offsets, original event identity unknown.
// 0x00000001400FB3C0
void sub_00000001400FB3C0(void* self,const Packet* packet){int id=packet->id;D2_ASSERT(self);Event event;event.mode=packet->mode;event.id=id;event.extra=packet->extra;*static_cast<volatile unsigned*>(&event.kind)=4;sub_00000001400CCE90(packet->type, (D2UnitStrc*)self, (EventArgs_1400CCE90*)(reinterpret_cast<int*>(&event)), 1, 0);}

