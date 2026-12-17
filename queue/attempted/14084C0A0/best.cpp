struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30*); // 0x000000014005CC30
struct Node{Node*next;unsigned long long key,other;};
struct Table{unsigned long long count;Node**data;};
inline Node* GetBucket(Table*self,unsigned long long index,Node**&snapshot){snapshot=self->data;return snapshot[index];}
// Non-original names; observed node payload at10 and canonical allocator Free slot.
// 0x000000014084C0A0
void sub_000000014084C0A0(Table*self){auto data=self->data;if(data){for(unsigned long long i=0;i<self->count;++i){auto node=GetBucket(self,i,data);if(node){do{auto next=node->next;sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>(node+1));sub_0000000140BB4BD0()->Free(node);node=next;}while(node);data=self->data;}}sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}




