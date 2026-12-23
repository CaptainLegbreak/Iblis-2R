struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer resultunused.
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Node{char pad[0x30];Node*next;};struct Extra{unsigned flags;char pad4[0x1c];unsigned long long firstCount;void*first;char pad30[0x18];unsigned long long secondCount;void*second;Node*list;};
struct Object{char pad[0xa8];Extra*extra;};
inline void Free(void*memory){sub_00000001407D0100();if(memory)reinterpret_cast<Allocator*>((char*)&allocator)->Free(memory);}
// 0x00000001402E65A0
void sub_00000001402E65A0(Object*object){auto extra=object->extra;if(extra){if(extra->flags&2){if(extra->first){sub_00000001407D0100();if(extra->first)reinterpret_cast<Allocator*>((char*)&allocator)->Free(extra->first);}extra->firstCount=0;extra->first=nullptr;if(extra->second){sub_00000001407D0100();if(extra->second)reinterpret_cast<Allocator*>((char*)&allocator)->Free(extra->second);}extra->secondCount=0;extra->second=nullptr;}auto node=extra->list;while(node){auto next=node->next;Free(node);node=next;}Free(extra);object->extra=nullptr;}}
