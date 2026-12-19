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
struct Group{Group** data;char pad[0x38];unsigned count;};
struct TargetData{char pad[0xf0];Target_14035EB80* target;};
struct Unit{int type;char pad[4];int id;char pad2[4];TargetData* data;};
#pragma pack(push,1)
struct Packet{unsigned char command,zero;int id;};
#pragma pack(pop)
// 0x14041B040
void sub_000000014041B040(void*,Unit* self,Unit* other){if(!self||!other||self->type!=0)return;auto client=self->data->target;if(!client||other->type!=0)return;auto second=other->data->target;if(!second)return;auto group=*reinterpret_cast<Group**>(reinterpret_cast<char*>(client)+0x2f0);if(!group)return;auto group2=*reinterpret_cast<Group**>(reinterpret_cast<char*>(second)+0x2f0);if(!group2)return;auto first=group->data;if(group!=group2){auto end=first+group->count;while(first!=end){if(*first==group2)goto Found;++first;}return;}Found:Packet packet;packet.id=other->id;packet.command=0x92;packet.zero=0;sub_000000014035FA10(client);int targetId=client->nId;
// non-original: compiler boundary retains observed target-ID snapshot before constructing the stack range.
_ReadWriteBarrier();StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(targetId,&range);}
