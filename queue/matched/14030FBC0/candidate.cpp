#include <intrin.h>
#include "D2Assert.h"
struct D2GameStrc;
struct Monster;
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;int mode;Monster* data;char pad18[0x9a];unsigned short token;char padB4[4];D2UnitStrc* related;char padC0[0x64];unsigned flags,flags2;};
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
struct StringRange_140313930 {const char* pBegin;const char* pEnd;};
struct IEventSink_140313930 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 {int nId;char pad4[0x268];int type,id;char pad2A4[4];D2UnitStrc* unit;char pad2B0[0x30];D2GameStrc* game;char pad2E8[0x228];unsigned flags;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
inline D2UnitStrc* Resolve(Target_140313930* target){D2_ASSERT(target);if(target->flags&1)return target->unit;if(!target->unit)return nullptr;auto unit=sub_000000014032BC80(target->game,target->type,target->id);if(!unit)target->unit=unit;
// non-original: compiler memory boundary models the observed packet reload after the client query.
_ReadWriteBarrier();return unit;}
#pragma pack(push,1)
struct Packet {unsigned char header,type;int id;unsigned short token;int value;};
#pragma pack(pop)
inline void SendPacket(Target_140313930* target,Packet& packet){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}
// 0x000000014030FBC0
void sub_000000014030FBC0(Target_140313930* target,unsigned char type,int id,unsigned short token,int value)
{
    // non-original: the body in a lambda, which gives the original's register and slot choice
    auto fnBody = [&]() -> void {Packet packet;packet.header=0xa5;packet.type=type;packet.id=id;packet.token=token;packet.value=0;auto unit=Resolve(target);if(unit&&unit->dwUnitType==type)packet.value=unit->dwUnitId==id?value:packet.value;SendPacket(target,packet);}; return fnBody(); }
