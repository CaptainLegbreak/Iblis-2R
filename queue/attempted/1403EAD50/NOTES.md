
## 2r-lanes0709-esk (esk), 2026-12-16 21:19:57

244B2diff best: head saved RAX vs original RCX, only MOV reg operand and CMP reg operand bytes. Common free outside removal arms and limit head variable to>=8 branch recovers entire244B body; initial duplicated frees/headlifetimes69diff. RemoveAny helper taking writablehead reference produced259B and is notbest. No steering aliases/types adopted. Actual state<8 sentinelhead excluded; state>=8 removablehead, unitstate11 after search evennotfound but onlyiflistnonnull.

```cpp
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, resultunused.
struct Heap;struct HeapVtbl {void* slots[4];void (*Free)(Heap*,void*);};struct Heap {HeapVtbl* pVtbl;};
extern Heap g_0000000141C1BEE0; // 0x0000000141C1BEE0
// iblis: differs typed view of the existing heap object at its proven Free virtualslot20.
struct Unit {int type;char pad[0x12c];int state;};
struct Node {Unit* unit;long long value;Node* next;Node* prev;};
struct Game {char pad[0x21e0];Node* lists[12];};
inline int GetType(Unit* unit) {if(!unit)return 6;return unit->type;}
inline Node* RemoveAny(Node* first,Node*& head,Unit* unit) {
 auto node=first;
 while(node && node->unit!=unit)node=node->next;
 if(node) {
  if(node==first) {head=node->next;if(node->next)node->next->prev=nullptr;}
  else {node->prev->next=node->next;if(node->next)node->next->prev=node->prev;}
 }
 return node;
}
// 0x00000001403EAD50
void sub_00000001403EAD50(Game* game,Unit* unit) {
 if(!game)return;
 if(!unit || (GetType(unit)!=0 && GetType(unit)!=1) || unit->state==11)return;
 int state=unit->state;
 auto node=game->lists[state];
 if(!node)return;
 if(state<8) {
  node=node->next;
  while(node && node->unit!=unit)node=node->next;
  if(node) {
   node->prev->next=node->next;
   if(node->next)node->next->prev=node->prev;
  }
 } else node=RemoveAny(node,game->lists[state],unit);
 if(node){sub_000000014075F1C0();g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,node);}
 unit->state=11;
}

```

## 2r-mkh0 (esk), 2026-12-19 00:37:45

Fresh-owner source identity audit: exact TARGETS_RemoveUnitNode primary Targets.cpp116 established independently by source-known CleanupDeath3E0A20 call position (MonsterMode585) and already MATCHED EndAttract45B500 full three-call sequence (SkillNec1076: alignment, state toggle, game/target removal). Whole244B current flow exactly corroborates11node sentinel, index<8 skipped head vs>=8 removablehead and doubly linked stores. Only direct dependency7D0100 already submitted; ordinary allocator virtualfree20 known.

All earlier0709 notes read fully. Work candidate was their discarded259B RemoveAny shape because brief preserves an existing work candidate; first compile reproduced259, then explicit queue/attempted/best.cpp copied and baseline244B/2 operand bytes reproduced. New hypothesis ONLY validated uintptr identity view of saved head comparison (same pointer bits, no memory/call/flags changes) was inert: still2 head-copy/CMP operand bytes RAX/nativeRCX. Three compiles total, one genuinely new probe; stopped rather than grammar churn. Baseline restored, no exact claim, no repeated old helper families.

Official pinned image and unchanged stock tools. No binary/diagnostic artifacts in Git.
