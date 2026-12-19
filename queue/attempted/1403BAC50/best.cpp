#include <cstring>
// Non-original minimal pooled packet/unit prefixes; fields correspond to the observed AD packet.
struct Packet{Packet* next;unsigned char header;char p9[7];int id,type;unsigned char flag;char p19[3];int value,x,y;char tail[8];};struct D2UnitStrc{int type;char pad[4];int id;char p[0x15c];Packet* head;Packet* tail;};struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0; // 0x0000000141E156B0
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E15748; // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403BAC50
void sub_00000001403BAC50(D2UnitStrc* owner,D2UnitStrc* source,unsigned char flag,int value,int x,int y){AcquireSRWLockExclusive(&g_0000000141E15748);auto packet=(Packet*)sub_0000000140BC8000(&g_0000000141E156B0);ReleaseSRWLockExclusive(&g_0000000141E15748);memset(packet,0,sizeof(*packet));packet->header=0xad;if(!source){packet->id=-1;packet->type=6;}else{packet->id=source->id;packet->type=source->type;}packet->x=x;packet->y=y;packet->flag=flag;packet->value=value;if(!owner->head)owner->head=packet;if(owner->tail)owner->tail->next=packet;owner->tail=packet;sub_00000001402AA2B0(owner);}

