#include <cstring>
// Non-original partial unit and pooled packet prefix layouts.
struct Packet{Packet* next;unsigned char header;char p[7];unsigned char type;char p2[3];int id;unsigned short value;char p3[2];int extra;char tail[16];};
struct D2UnitStrc{unsigned type,kind,id;char p[4];void* data;char pad[0x150];Packet* first;Packet* last;};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0; // 0x0000000141E156B0
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141E15748; // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
// 0x00000001403BAE30
void sub_00000001403BAE30(D2UnitStrc* unit,int value){sub_000000014029D1C0((D2UnitStrc*)unit, 18, 0);AcquireSRWLockExclusive(&g_0000000141E15748);auto packet=(Packet*)sub_0000000140BC8000(&g_0000000141E156B0);ReleaseSRWLockExclusive(&g_0000000141E15748);memset(packet,0,sizeof(*packet));packet->header=0xa5;if(!unit){packet->type=6;packet->id=-1;packet->value=(unsigned short)value;}else{packet->type=(unsigned char)unit->type;packet->id=unit->id;packet->value=(unsigned short)value;}packet->extra=unit&&unit->type==0?*(int*)((char*)unit->data+0x204):0;if(!unit->first)unit->first=packet;if(unit->last)unit->last->next=packet;unit->last=packet;sub_00000001402AA2B0(unit);}

