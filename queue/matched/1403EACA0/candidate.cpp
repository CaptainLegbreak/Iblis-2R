#include <intrin.h>
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct D2UnitStrc{int dwUnitType;char pad4[0x12c];int group;};
struct Node{D2UnitStrc*unit;void*unknown;Node*next;};struct Game{char pad[0x21e0];Node*lists[11];};
// 0x00000001403EACA0
void sub_00000001403EACA0(Game*game,D2UnitStrc*unit){if(!game||!unit)return;int type=unit->dwUnitType;if(type!=0){
// non-original: zero-code boundary retains the observed separate player/monster guards.
_ReadWriteBarrier();if(type!=1)return;}int group=unit->group;if(group==11)return;auto&head=game->lists[group];auto node=head;while(node){auto next=node->next;if(node->unit)node->unit->group=11;sub_000000014075F1C0();reinterpret_cast<Allocator*>((char*)&allocator)->Free(node);node=next;}head=nullptr;}
