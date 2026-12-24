struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer resultunused.
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern char g_0000000141C1BEE0[]; // 0x0000000141C1BEE0
struct Node{char pad[0x10];Node*next;};struct Block{void*data;char pad8[0x10];Block*next;};
struct Buffer_1402B3DB0{void*pData;long long nSize,nCapacity,n18;};struct Object_1402B3DB0{Buffer_1402B3DB0 tFirst,tSecond,tThird;};
void sub_00000001402B3DB0(Object_1402B3DB0*); // 0x00000001402B3DB0
struct Extra{Node*first;Block*second;char pad10[0x10];Object_1402B3DB0 buffers;};struct Object{char pad[0x88];Extra*extra;};
inline void ClearBuffers(Extra*extra){extra->buffers.tFirst.nSize=0;extra->buffers.tSecond.nSize=0;extra->buffers.tThird.nSize=0;}
// 0x00000001402B3A30
void sub_00000001402B3A30(Object*object){auto extra=object->extra;if(extra){ClearBuffers(extra);extra=object->extra;if(extra){auto first=extra->first;while(first){auto node=first;first=first->next;sub_000000014075F1C0();reinterpret_cast<Allocator*>(g_0000000141C1BEE0)->Free(node);}extra->first=nullptr;auto second=extra->second;while(second){auto block=second;second=second->next;sub_000000014075F1C0();if(block->data)reinterpret_cast<Allocator*>(g_0000000141C1BEE0)->Free(block->data);sub_000000014075F1C0();reinterpret_cast<Allocator*>(g_0000000141C1BEE0)->Free(block);}sub_000000014075F1C0();sub_00000001402B3DB0(&extra->buffers);reinterpret_cast<Allocator*>(g_0000000141C1BEE0)->Free(extra);object->extra=nullptr;}}}
