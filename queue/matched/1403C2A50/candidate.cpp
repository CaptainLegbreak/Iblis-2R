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
struct Group{Group** data;char pad[0x38];unsigned count;};
struct TargetData{char pad[0xf0];Target_140313930* target;};
struct Unit{int type;char pad[4];int id;char pad2[4];TargetData* data;};
#pragma pack(push,1)
struct Packet{unsigned char command,zero;int id;};
#pragma pack(pop)
// 0x1403C2A50
void sub_00000001403C2A50(void*,Unit* self,Unit* other){if(!self||!other||self->type!=0)return;auto client=self->data->target;if(!client||other->type!=0)return;auto second=other->data->target;if(!second)return;auto group=*reinterpret_cast<Group**>(reinterpret_cast<char*>(client)+0x2C0);if(!group)return;auto group2=*reinterpret_cast<Group**>(reinterpret_cast<char*>(second)+0x2C0);if(!group2)return;auto first=group->data;if(group!=group2){auto end=first+group->count;while(first!=end){if(*first==group2)goto Found;++first;}return;}Found:Packet packet;packet.id=other->id;packet.command=0x92;packet.zero=0;sub_00000001403147B0(client);int targetId=client->nId;
// non-original: compiler boundary retains observed target-ID snapshot before constructing the stack range.
_ReadWriteBarrier();StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(targetId,&range);}
