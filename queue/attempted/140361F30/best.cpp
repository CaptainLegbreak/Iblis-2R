#include <intrin.h>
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

struct Target_14035EB80{int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct Data{char pad[0xf0];Target_14035EB80* target;};
struct Unit{int type;char pad[12];Data* data;};
struct Input{int x,y;unsigned short value;unsigned short pad;int kind;};
#pragma pack(push,1)
struct Packet{unsigned char command,zero;unsigned char kind;unsigned short value;int y,x;};
#pragma pack(pop)
static __forceinline Target_14035EB80* Tgt(Unit* u) { return u->type == 0 ? u->data->target : nullptr; }
static __forceinline void SendClick(Unit* unit, int kind, int x, int y, unsigned short value)
{
    Target_14035EB80* target = Tgt(unit);
    Packet packet;
    packet.command = 0x7a;
    packet.zero = 0;
    packet.kind = kind;
    packet.value = value;
    packet.x = x;
    packet.y = y;
    if (target)
    {
        sub_000000014035FA10(target);
        StringRange_14035EB80 range = {reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet)};
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId, &range);
    }
}
// 0x0000000140361F30
void sub_0000000140361F30(void*, Unit* unit, const Input* in)
{
    if (unit)
        SendClick(unit, in->kind, in->x, in->y, in->value);
}
