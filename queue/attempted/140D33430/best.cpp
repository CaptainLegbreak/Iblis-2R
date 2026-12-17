struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node{Node*next;char gap8[0x10];bool first;char gap19[0xB];bool second;~Node(){second=false;first=false;}};
struct Owner{unsigned long long count;Node**data;};
// non-original: selected read-only bucket refresh follows observed reload after a nonempty chain.
// 0x0000000140D33430
void sub_0000000140D33430(Owner*self){auto buckets=self->data;if(buckets){for(unsigned long long i=0;i<self->count;++i){auto node=buckets[i];if(node){do{auto next=node->next;node->~Node();sub_0000000140BB4BD0()->Free(node);node=next;}while(node);buckets=*reinterpret_cast<Node** volatile const*>(&self->data);}}sub_0000000140BB4BD0()->Free(buckets);self->data=nullptr;}}
