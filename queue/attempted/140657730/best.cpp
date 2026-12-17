struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_1400F8AF0;
void sub_00000001400F8AF0(Object_1400F8AF0**); // 0x00000001400861A0
struct Node{Node*next;unsigned long long key;};
struct Table{unsigned long long count;Node**data;};
// Non-original names; observed node payload at10 and canonical allocator Free slot.
// 0x0000000140657730
void sub_0000000140657730(Table*self){auto data=self->data;if(data){for(unsigned long long i=0;i<self->count;++i){auto node=data[i];if(node){do{auto next=node->next;sub_00000001400F8AF0(reinterpret_cast<Object_1400F8AF0**>(node+1));sub_0000000140BB4BD0()->Free(node);node=next;}while(node);data=self->data;}}sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}


