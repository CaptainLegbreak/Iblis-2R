#include <intrin.h>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer result unused.
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct D2UnitStrc{int dwUnitType;char pad4[0x12c];int group;};
struct Node{D2UnitStrc*unit;void*unknown;Node*next;};struct Game{char pad[0x21e0];Node*lists[11];};
// 0x0000000140436930
void sub_0000000140436930(Game*game,D2UnitStrc*unit){if(!game||!unit)return;int type=unit->dwUnitType;if(type!=0){
// non-original: zero-code boundary retains the observed separate player/monster guards.
_ReadWriteBarrier();if(type!=1)return;}int group=unit->group;if(group==11)return;auto&head=game->lists[group];auto node=head;while(node){auto next=node->next;if(node->unit)node->unit->group=11;sub_00000001407D0100();reinterpret_cast<Allocator*>((char*)&allocator)->Free(node);node=next;}head=nullptr;}
