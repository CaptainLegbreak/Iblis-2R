#include <intrin.h>
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930{int nId;};void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
// iblis: differs this unit declares it on its own view of the same types
#pragma pack(push,1)
struct Small{unsigned char command,value;unsigned short id,a;};struct Medium{unsigned char command;unsigned short id,value,a;};struct Large{unsigned char command;unsigned short id,a;unsigned value;};
#pragma pack(pop)
template<class Packet>__forceinline void Send(Target_140313930*target,Packet&packet){if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
// 0x000000014030F6E0
void sub_000000014030F6E0(Target_140313930*target,unsigned short id,unsigned value,unsigned short a)
{
    // non-original: the body in a lambda, which gives the original's register and slot choice
    auto fnBody = [&]() -> void {
// Labelled frame-address intrinsic boundary models the observed persistent frame pointer.
(void)_AddressOfReturnAddress();if(value<255){Small p;p.command=0x1d;p.id=id;p.value=static_cast<unsigned char>(value);p.a=a;Send(target,p);}else if(value<65535){Medium p;p.id=id;p.command=0x1e;p.value=static_cast<unsigned short>(value);p.a=a;Send(target,p);}else{Large p;p.id=id;p.command=0x1f;p.value=value;p.a=a;Send(target,p);}}; return fnBody(); }
