#include "D2Assert.h"
struct Data_14027D9A0{char pad[8];unsigned char value,kind;};struct D2UnitStrc_14027D9A0{int dwUnitType;char pad4[4];int dwUnitId;char padC[4];Data_14027D9A0*pData;};
unsigned char sub_000000014027D9A0(D2UnitStrc_14027D9A0*); // 0x000000014027D9A0
// iblis: differs the same object, seen through the types this unit names
struct Target_14035EB80{int nId;};struct StringRange_14035EB80{const char*pBegin,*pEnd;};
struct IEventSink_14035EB80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet{unsigned char header,kind,value;int id;unsigned short first,second;unsigned char flags;};
#pragma pack(pop)
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014035E450
void sub_000000014035E450(Target_14035EB80*target,D2UnitStrc_14027D9A0*unit,unsigned char flags,unsigned short first,unsigned short second){
    ParamHold<unsigned char> t_flags(flags);
    ParamHold<unsigned short> t_first(first);unsigned savedFlags=t_flags.v;unsigned savedFirst=t_first.v;Packet packet;packet.header=0x60;D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType==2);packet.kind=unit->pData->kind;packet.value=sub_000000014027D9A0(unit);packet.id=unit->dwUnitId;packet.second=second;packet.first=static_cast<unsigned short>(savedFirst);packet.flags=static_cast<unsigned char>(savedFlags);if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
