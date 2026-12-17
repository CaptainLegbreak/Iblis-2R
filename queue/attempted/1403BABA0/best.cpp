#include <cstring>
// Non-original partial unit and pooled packet prefix layouts.
struct Packet{Packet* next;unsigned char header;char p[7];unsigned char type;char p2[3];int id;unsigned char value;char tail[23];};
struct D2UnitStrc{unsigned type,kind,id;char pad[0x15c];Packet* first;Packet* last;};
struct sub_0000000140BC7BB0_Object;extern sub_0000000140BC7BB0_Object g_0000000141E156B0; // 0x0000000141E156B0
extern void* g_0000000141E15748; // 0x0000000141E15748
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
// 0x00000001403BABA0
void sub_00000001403BABA0(D2UnitStrc* unit,unsigned char value){AcquireSRWLockExclusive(&g_0000000141E15748);auto packet=(Packet*)sub_0000000140BC8000(&g_0000000141E156B0);ReleaseSRWLockExclusive(&g_0000000141E15748);memset(packet,0,sizeof(*packet));packet->header=0xab;packet->type=unit?(unsigned char)unit->type:6;int id=-1;if(unit)id=unit->id;packet->id=id;packet->value=value;if(!unit->first)unit->first=packet;if(unit->last)unit->last->next=packet;unit->last=packet;sub_00000001402AA2B0(unit);}
