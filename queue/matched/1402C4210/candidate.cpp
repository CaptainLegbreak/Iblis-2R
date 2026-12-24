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

struct Target_140313930{int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct D2ActiveRoomStrc;// non-original: volatile scalar view preserves the observed full-width type snapshot before byte validation.
struct D2UnitStrc{volatile int type;char pad[4];int id;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
struct RoomList{D2ActiveRoomStrc** data;char pad[0x38];unsigned count;};
#pragma pack(push,1)
struct Packet{unsigned char command,type;int id;};
#pragma pack(pop)
// 0x1402C4210
void sub_00000001402C4210(Target_140313930* client,D2UnitStrc* unit){if(!unit)return;auto room=UNITS_GetRoom(unit);auto list=*reinterpret_cast<RoomList**>(reinterpret_cast<char*>(client)+0x2C0);D2_ASSERT(list);unsigned count=list->count;auto data=list->data;for(unsigned i=0;i<count;++i,++data){auto candidate=*data;D2_ASSERT(candidate);if(room==candidate){int type=unit->type;int id=unit->id;D2_ASSERT((unsigned char)type!=3);Packet packet;packet.command=10;packet.type=(unsigned char)type;packet.id=id;sub_00000001403147B0(client);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId,&range);return;}}}
