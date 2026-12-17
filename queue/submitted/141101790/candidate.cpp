struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_1411018B0;
Object_1411018B0* sub_00000001411018B0(Object_1411018B0*); // 0x00000001411018B0
struct Node{Node*next;};struct Owner{unsigned long long count;Node**data;};
// non-original: chain-header view overlays observed next0 on the actual destructor object's opaque header; canonical destructor ABI retained.
// 0x0000000141101790
void sub_0000000141101790(Owner*self){if(self->data){for(unsigned long long i=0;i<self->count;++i){auto node=self->data[i];while(node){auto next=node->next;sub_00000001411018B0(reinterpret_cast<Object_1411018B0*>(node));sub_0000000140BB4BD0()->Free(node);node=next;}}auto data=self->data;sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}
