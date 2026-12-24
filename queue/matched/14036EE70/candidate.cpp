#include <cstring>
// Non-original partial unit and pooled packet prefix layouts.
struct Packet{Packet* next;unsigned char header;char p[7];unsigned char type;char p2[3];int id;unsigned char value;char p3[3];int extra;char tail[16];};
struct D2UnitStrc{unsigned type,kind,id;char p[4];void* data;char pad[0x150];Packet* first;Packet* last;};
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26430; // 0x0000000141D26430
struct _RTL_SRWLOCK{void* Ptr;};
extern _RTL_SRWLOCK g_0000000141D264C8; // 0x0000000141D264C8
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
void sub_0000000140262540(D2UnitStrc*); // 0x0000000140262540
// 0x000000014036EE70
void sub_000000014036EE70(D2UnitStrc* unit,unsigned char value){AcquireSRWLockExclusive(&g_0000000141D264C8);auto packet=(Packet*)sub_0000000140B4DC60(&g_0000000141D26430);ReleaseSRWLockExclusive(&g_0000000141D264C8);memset(packet,0,sizeof(*packet));packet->header=0xab;packet->type=!unit?6:(unsigned char)unit->type;packet->id=!unit?-1:unit->id;packet->value=value;if(!unit->first)unit->first=packet;if(unit->last)unit->last->next=packet;unit->last=packet;sub_0000000140262540(unit);}

