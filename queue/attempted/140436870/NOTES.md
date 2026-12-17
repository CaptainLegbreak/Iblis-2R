
## 2r-lanes0709-esk (esk), 2026-12-16 20:56:30

Honest contiguous20-byte zero initialization gives179 vs180 B: compiler emits XORPS/MOVUPS plus finalDWORD versus original three scalar zero stores at tail+0,+8,+16. Actual null-safe GetType sentinel6 recovers original type tests; direct0/1 test folds range. Explicit typed global heap vtable preserves real dispatch, declaration differences labelled with existing actual initializer body. Tried packed union tail with scalar ctor: EQUAL180B but REJECTED because artificial scalar initialization view has no source/layout evidence beyond desired instruction stores. Not submitted. Current candidate is honest memset179 B; best.cpp may rejected union180B, do not adopt without independent original-source evidence.

```cpp
#include <new>
#include <cstring>
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted definition returns its static HeapInit pointer; result unused here.
struct Heap;
struct HeapVtbl { void* slot0; void* (*Allocate)(Heap*,unsigned long long,unsigned long long); };
struct Heap { HeapVtbl* pVtbl; };
// Non-original explicit vtable view preserves dispatch through the live global object.
extern Heap g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs typed view of the existing heap object for its observed slot1 virtual allocation.
struct Unit { int type; char pad[0x12c]; int state; };
struct Node { Unit* unit; int field8; int fieldC; Node* next; Node* prev; };
struct Game { char pad[0x21e0]; Node* heads[10]; };
static inline int GetType(Unit* unit) { if(!unit) return 6; return unit->type; }
// 0x0000000140436870
void sub_0000000140436870(Game* game, Unit* unit, void* unused, int state)
{
 if(!game) return;
 if(!unit || unit->state!=11 || (state!=8 && state!=9) || (GetType(unit)!=0 && GetType(unit)!=1)) return;
 auto old=game->heads[state];
 sub_00000001407D0100();
 auto node=static_cast<Node*>(g_0000000141D0B100.pVtbl->Allocate(&g_0000000141D0B100,32,16));
 std::memset(&node->fieldC,0,20);
 node->unit=unit; node->field8=0;
 game->heads[state]=node;
 if(old) { node->next=old; old->prev=node; }
 unit->state=state;
}

```
