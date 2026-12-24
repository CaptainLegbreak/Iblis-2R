// iblis: std:c++17
struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
void sub_0000000140311730(Target_140313930*,void*,int,int,int,unsigned short,int,int,int); // 0x140311730
// iblis: differs Observed caller forwards full32-bit mode; canonical sender consumes its low byte.
struct PlayerData{char pad[0xf0];Target_140313930* target;};struct Unit{int type;char pad[12];PlayerData* data;};
struct Fields{int a,b;unsigned short word;char pad[2];int mode;int wide0,wide1,wide2;};
#pragma pack(push,1)
struct SmallPacket{unsigned char header,zero,mode;unsigned short word;int b,a;};
#pragma pack(pop)
inline Target_140313930* Client(Unit* unit)
{
    if (unit && unit->type == 0)
        return unit->data->target;
    return nullptr;
}
inline void SendSmall(Target_140313930* client, int mode, int a, int b, unsigned short word)
{
    SmallPacket packet;
    packet.header = 0x7a;
    packet.zero = 1;
    packet.mode = mode;
    packet.word = word;
    packet.a = a;
    packet.b = b;
    if (client)
    {
        sub_00000001403147B0(client);
        StringRange_140313930 range = { reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId, &range);
    }
}
// 0x140318550
void sub_0000000140318550(void*, Unit* unit, Fields* fields)
{
    if (!fields->wide0 && !fields->wide1)
        SendSmall(Client(unit), fields->mode, fields->a, fields->b, fields->word);
    else
        sub_0000000140311730(Client(unit), unit, fields->mode, fields->a, fields->b, fields->word, fields->wide2, fields->wide0, fields->wide1);
}
