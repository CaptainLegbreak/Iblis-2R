#include "D2Assert.h"
struct Data_140236B10{char pad[8];unsigned char value,kind;};struct D2UnitStrc_140236B10{int dwUnitType;char pad4[4];int dwUnitId;char padC[4];Data_140236B10*pData;};
unsigned char sub_0000000140236B10(D2UnitStrc_140236B10*); // 0x0000000140236B10
// iblis: differs the same object, seen through the types this unit names
struct Target_140313930{int nId;};struct StringRange_140313930{const char*pBegin,*pEnd;};
struct IEventSink_140313930{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_140313930*);};
extern char g_0000000141915830[]; // 0x0000000141915830
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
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

// 0x0000000140313200
void sub_0000000140313200(Target_140313930*target,D2UnitStrc_140236B10*unit,unsigned char flags,unsigned short first,unsigned short second){
    ParamHold<unsigned char> t_flags(flags);
    ParamHold<unsigned short> t_first(first);unsigned savedFlags=t_flags.v;unsigned savedFirst=t_first.v;Packet packet;packet.header=0x60;D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType==2);packet.kind=unit->pData->kind;packet.value=sub_0000000140236B10(unit);packet.id=unit->dwUnitId;packet.second=second;packet.first=static_cast<unsigned short>(savedFirst);packet.flags=static_cast<unsigned char>(savedFlags);if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
