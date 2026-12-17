struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Value;
void sub_0000000140085E30(Value*); // 0x0000000140085E30
struct Node{Node*next;unsigned long long key;};
struct Table{unsigned long long count;Node**data;};
// Non-original semantic clear-one-bucket helper returning live bucket storage.
inline Node** ClearBucket(Table*self,Node*node,Node**data){while(node){auto next=node->next;sub_0000000140085E30(reinterpret_cast<Value*>(node+1));sub_0000000140BB4BD0()->Free(node);node=next;data=self->data;}return data;}
// 0x000000014016E2B0
void sub_000000014016E2B0(Table*self){auto data=self->data;if(data){for(unsigned long long i=0;i<self->count;++i){data=ClearBucket(self,data[i],data);}sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}
