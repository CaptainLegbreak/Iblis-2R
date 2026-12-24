#include "D2Assert.h"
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

struct Target_140313930{int nId;char pad[0x2B4];unsigned char connected;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct Data{char pad[0xf0];Target_140313930* target;};
struct Unit{int type;char pad[12];Data* data;};
#pragma pack(push,1)
struct Packet{unsigned char command;unsigned long long value;unsigned char tail;};
#pragma pack(pop)
// 0x1403B3C40
int sub_00000001403B3C40(void*,Unit* unit){Target_140313930* target=nullptr;if(unit&&unit->type==0)target=unit->data->target;D2_ASSERT(target);if(target->connected==1){Packet packet;packet.command=0x53;packet.value=2;packet.tail=0;sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}return 0;}
