struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slots[4];void (*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141C1BEE0
struct Event {unsigned short field0;unsigned short flags;int type;int id;char padc[0x1c];Event* prev;Event* next;};
struct Unit {char pad[0xe0];Event* first;};
// 0x000000014037DFF0
void sub_000000014037DFF0(void* unused,Unit* unit,int type,int id) {
 if(!unit)return;
 for(auto event=unit->first;event;) {
  auto next=event->next;
  if(event->type==type && event->id==id) {
   if(event->flags&1)event->flags|=2;
   else {
    if(event->prev)event->prev->next=next;else unit->first=next;
    if(event->next)event->next->prev=event->prev;
    sub_000000014075F1C0();
    allocator.pVtbl->Free(&allocator,event);
   }
  }
  event=next;
 }
}
