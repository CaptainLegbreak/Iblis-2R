#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted definition returns its static HeapInit pointer; result unused here.
struct IAllocator_415AEB00;
struct HeapVtbl { void* slot0; void* (*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long); };
struct IAllocator_415AEB00 { HeapVtbl* pVtbl; };
// Non-original explicit vtable view preserves dispatch through the live global object.
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct Unit { int type; char pad[0x12c]; int state; };
#pragma pack(push,4)
struct ZeroTail { unsigned a[5]; };
#pragma pack(pop)
// Non-original union storage view expresses the observed contiguous20-byte initialization;
// linked fields retain their independently proved offsets10 and18.
#pragma pack(push,4)
struct Node { Unit* unit; int field8; int fieldC; Node* next; Node* prev; };
#pragma pack(pop)
struct Game { char pad[0x21e0]; Node* heads[10]; };
static inline int GetType(Unit* unit) { if(!unit) return 6; return unit->type; }
// 0x00000001404367B0
void sub_00000001404367B0(Game* game, Unit* unit, void* unused, int state)
{
 if(!game) return;
 if(!unit || unit->state!=11 || state>=8 || (GetType(unit)!=0 && GetType(unit)!=1)) return;
 auto head=game->heads[state];
 if(!head || !head->unit) return;
 sub_00000001407D0100();
 auto node=static_cast<Node*>(allocator.pVtbl->Allocate(&allocator,32,16));
 memset(node,0,sizeof(Node));
 node->unit=unit; node->field8=0;
 node->next=head->next; node->prev=head;
 if(head->next) head->next->prev=node;
 head->next=node;
 unit->state=state;
}
