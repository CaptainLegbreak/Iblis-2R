#include <cstring>
#include "D2Assert.h"
// Non-original partial pooled packet and unit queue layouts.
struct Packet{Packet* next;unsigned char header;char pad[7];int sourceId;unsigned short stat;char gap[2];int value;char tail[20];};
struct D2UnitStrc{int type;char pad[4];int id;char p[0x15c];Packet* head;Packet* tail;};
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26430; // 0x0000000141D26430
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141D264C8; // 0x0000000141D264C8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
void sub_0000000140262540(D2UnitStrc*); // 0x0000000140262540
// 0x000000014036ED90
void sub_000000014036ED90(D2UnitStrc* source,unsigned short stat,int value){D2_ASSERT(stat<255);AcquireSRWLockExclusive(&g_0000000141D264C8);auto packet=(Packet*)sub_0000000140B4DC60(&g_0000000141D26430);ReleaseSRWLockExclusive(&g_0000000141D264C8);memset(packet,0,sizeof(*packet));packet->header=0x9e;int id=-1;if(source)id=source->id;packet->sourceId=id;packet->stat=stat;packet->value=value;if(!source->head)source->head=packet;if(source->tail)source->tail->next=packet;source->tail=packet;sub_0000000140262540(source);}
