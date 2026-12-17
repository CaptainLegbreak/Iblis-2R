struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array_0000000140085F80;
void sub_0000000140085F80(Array_0000000140085F80*); // 0x0000000140085F80
struct Node{Node*next;unsigned long long key;};
struct Table{unsigned long long count;Node**data;};
inline Node* GetBucket(Table*self,unsigned long long index,Node**&snapshot){snapshot=self->data;return snapshot[index];}
// Non-original names; observed node payload at10 and canonical allocator Free slot.
// 0x0000000140842990
void sub_0000000140842990(Table*self){auto data=self->data;if(data){for(unsigned long long i=0;i<self->count;++i){auto node=GetBucket(self,i,data);if(node){do{auto next=node->next;sub_0000000140085F80(reinterpret_cast<Array_0000000140085F80*>(node+1));sub_0000000140BB4BD0()->Free(node);node=next;}while(node);data=self->data;}}sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}




