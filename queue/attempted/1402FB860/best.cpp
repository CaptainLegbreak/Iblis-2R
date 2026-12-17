struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs initializer resultunused.
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern char g_0000000141D0B100[]; // 0x0000000141D0B100
struct Node{char pad[0x10];Node*next;};struct Block{void*data;char pad8[0x10];Block*next;};
struct Buffer_1402FBBE0{void*pData;long long nSize,nCapacity,n18;};struct Object_1402FBBE0{Buffer_1402FBBE0 tFirst,tSecond,tThird;};
void sub_00000001402FBBE0(Object_1402FBBE0*); // 0x00000001402FBBE0
struct Extra{Node*first;Block*second;char pad10[0x10];Object_1402FBBE0 buffers;};struct Object{char pad[0x88];Extra*extra;};
inline void ClearBuffers(Extra*extra){extra->buffers.tFirst.nSize=0;extra->buffers.tSecond.nSize=0;extra->buffers.tThird.nSize=0;}
// 0x00000001402FB860
void sub_00000001402FB860(Object*object){auto extra=object->extra;if(extra){ClearBuffers(extra);extra=object->extra;if(extra){auto first=extra->first;while(first){auto node=first;first=first->next;sub_00000001407D0100();reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(node);}extra->first=nullptr;auto second=extra->second;while(second){auto block=second;second=second->next;sub_00000001407D0100();if(block->data)reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(block->data);sub_00000001407D0100();reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(block);}sub_00000001407D0100();sub_00000001402FBBE0(&extra->buffers);reinterpret_cast<Allocator*>(g_0000000141D0B100)->Free(extra);object->extra=nullptr;}}}
