#include "D2Assert.h"
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80{int nId;char pad[0x2e4];unsigned char connected;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct Data{char pad[0xf0];Target_14035EB80* target;};
struct Unit{int type;char pad[12];Data* data;};
#pragma pack(push,1)
struct Packet{unsigned char command;unsigned long long value;unsigned char tail;};
#pragma pack(pop)
// 0x14040C3D0
int sub_000000014040C3D0(void*,Unit* unit){Target_14035EB80* target=nullptr;if(unit&&unit->type==0)target=unit->data->target;D2_ASSERT(target);if(target->connected==1){Packet packet;packet.command=0x53;packet.value=2;packet.tail=0;sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}return 0;}
