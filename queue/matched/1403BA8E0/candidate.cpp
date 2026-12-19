#include "D2Assert.h"
struct D2GameStrc;
struct Monster;
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;int mode;Monster* data;char pad18[0x9a];unsigned short token;char padB4[4];D2UnitStrc* related;char padC0[0x64];unsigned flags,flags2;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs Verified submitted 1403772D0 returns the found D2UnitStrc pointer; older void declarations omit its consumed return.
struct StringRange_14035EB80 {const char* pBegin;const char* pEnd;};
struct IEventSink_14035EB80 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 {int nId;char pad4[0x298];int type,id;char pad2A4[4];D2UnitStrc* unit;char pad2B0[0x30];D2GameStrc* game;char pad2E8[0x228];unsigned flags;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
inline D2UnitStrc* Resolve(Target_14035EB80* target){D2_ASSERT(target);if(target->flags&1)return target->unit;if(!target->unit)return nullptr;auto unit=sub_00000001403772D0(target->game,target->type,target->id);if(!unit)target->unit=unit;return unit;}
#pragma pack(push,1)
struct Packet {unsigned char header,type;int id;unsigned short token;};
#pragma pack(pop)
inline void Send(Target_14035EB80* target,Packet input){Packet packet=input;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
// 0x00000001403BA8E0
void sub_00000001403BA8E0(D2UnitStrc* source,Target_14035EB80* target){auto related=source->related;if(related&&Resolve(target)!=related)return;Packet packet;packet.id=source->dwUnitId;// non-original: volatile scalar view retains the observed full-width unit-type read before packet truncation.
packet.type=static_cast<unsigned char>(*reinterpret_cast<volatile int*>(&source->dwUnitType));packet.token=source->token;packet.header=0x2c;Send(target,packet);}
