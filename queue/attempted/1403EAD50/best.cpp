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
 } else {
  auto head=node;
  while(node && node->unit!=unit)node=node->next;
  if(node) {
   if(node==head) {game->lists[state]=node->next;if(node->next)node->next->prev=nullptr;}
   else {node->prev->next=node->next;if(node->next)node->next->prev=node->prev;}
  }
 }
 if(node){sub_000000014075F1C0();g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,node);}
 unit->state=11;
}
