struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, unused here.
struct IAllocator_415AEB00;struct HeapVtbl {void* slots[4];void (*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00 {HeapVtbl* pVtbl;};
extern IAllocator_415AEB00 allocator; // 0x0000000141D0B100
struct Event {unsigned short field0;unsigned short flags;int type;int id;char padc[0x1c];Event* prev;Event* next;};
struct Unit {char pad[0xe0];Event* first;};
// 0x00000001403C9CA0
void sub_00000001403C9CA0(void* unused,Unit* unit,int type,int id) {
 if(!unit)return;
 for(auto event=unit->first;event;) {
  auto next=event->next;
  if(event->type==type && event->id==id) {
   if(event->flags&1)event->flags|=2;
   else {
    if(event->prev)event->prev->next=next;else unit->first=next;
    if(event->next)event->next->prev=event->prev;
    sub_00000001407D0100();
    allocator.pVtbl->Free(&allocator,event);
   }
  }
  event=next;
 }
}
