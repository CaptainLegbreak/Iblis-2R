#include <cstring>
#include "D2Assert.h"
// Non-original partial pooled packet and unit queue layouts.
struct Packet{Packet* next;unsigned char header;char pad[7];int sourceId;unsigned short stat;char gap[2];int value;char tail[20];};
struct D2UnitStrc{int type;char pad[4];int id;char p[0x15c];Packet* head;Packet* tail;};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0; // 0x0000000141E156B0
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E15748; // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403BAAC0
void sub_00000001403BAAC0(D2UnitStrc* source,unsigned short stat,int value){D2_ASSERT(stat<255);AcquireSRWLockExclusive(&g_0000000141E15748);auto packet=(Packet*)sub_0000000140BC8000(&g_0000000141E156B0);ReleaseSRWLockExclusive(&g_0000000141E15748);memset(packet,0,sizeof(*packet));packet->header=0x9e;int id=-1;if(source)id=source->id;packet->sourceId=id;packet->stat=stat;packet->value=value;if(!source->head)source->head=packet;if(source->tail)source->tail->next=packet;source->tail=packet;sub_00000001402AA2B0(source);}
