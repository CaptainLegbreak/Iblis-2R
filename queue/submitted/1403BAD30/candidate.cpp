#include <cstring>
// Non-original partial pooled packet and unit queue layouts.
struct Packet{Packet* next;unsigned char header;char pad[7];unsigned char kind;char p;unsigned short x,y;char p2[2];int sourceType,sourceId,targetType,targetId,first,second;};
struct D2UnitStrc{int type;char pad[4];int id;char p[0x15c];Packet* head;Packet* tail;};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0; // 0x0000000141E156B0
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E15748; // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403BAD30
void sub_00000001403BAD30(D2UnitStrc* source,D2UnitStrc* target,unsigned short x,unsigned short y,int first,int second,unsigned char kind){AcquireSRWLockExclusive(&g_0000000141E15748);auto packet=(Packet*)sub_0000000140BC8000(&g_0000000141E156B0);ReleaseSRWLockExclusive(&g_0000000141E15748);memset(packet,0,sizeof(*packet));packet->kind=kind;const int none=-1;packet->header=0xa3;packet->x=x;packet->y=y;int id;if(!source){packet->sourceType=6;id=none;}else{packet->sourceType=source->type;id=source->id;}packet->sourceId=id;packet->first=first;packet->second=second;id=none;if(target){packet->targetType=target->type;id=target->id;}packet->targetId=id;if(!source->head)source->head=packet;if(source->tail)source->tail->next=packet;source->tail=packet;sub_00000001402AA2B0(source);}
