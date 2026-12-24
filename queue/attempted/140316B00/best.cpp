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

struct Target_140313930{int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct Data{char pad[0xf0];Target_140313930* target;};
struct Unit{int type;char pad[12];Data* data;};
struct Input{int x,y;unsigned short value;unsigned short pad;int kind;};
#pragma pack(push,1)
struct Packet{unsigned char command,zero;unsigned char kind;unsigned short value;int y,x;};
#pragma pack(pop)
static __forceinline Target_140313930* Tgt(Unit* u) { return u->type == 0 ? u->data->target : nullptr; }
static __forceinline void SendClick(Unit* unit, int kind, int x, int y, unsigned short value)
{
    Target_140313930* target = Tgt(unit);
    Packet packet;
    packet.command = 0x7a;
    packet.zero = 0;
    packet.kind = kind;
    packet.value = value;
    packet.x = x;
    packet.y = y;
    if (target)
    {
        sub_00000001403147B0(target);
        StringRange_140313930 range = {reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet)};
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId, &range);
    }
}
// 0x0000000140316B00
void sub_0000000140316B00(void*, Unit* unit, const Input* in)
{
    if (unit)
        SendClick(unit, in->kind, in->x, in->y, in->value);
}
