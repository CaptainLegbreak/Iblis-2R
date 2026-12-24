struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_14107D600;
Object_14107D600* sub_000000014107D600(Object_14107D600*); // 0x000000014107D600
struct Node{Node*next;};struct Owner{unsigned long long count;Node**data;};
// non-original: chain-header view overlays observed next0 on the actual destructor object's opaque header; canonical destructor ABI retained.
// 0x000000014107D3C0
void sub_000000014107D3C0(Owner*self){if(self->data){for(unsigned long long i=0;i<self->count;++i){auto node=self->data[i];while(node){auto next=node->next;sub_000000014107D600(reinterpret_cast<Object_14107D600*>(node));sub_0000000140B3AC60()->Free(node);node=next;}}auto data=self->data;sub_0000000140B3AC60()->Free(data);self->data=nullptr;}}
