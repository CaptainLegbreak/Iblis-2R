struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array{Array*next;char gap8[0x10];bool first;char gap19[0xB];bool second;~Array(){second=false;first=false;}};
struct Owner{unsigned long long count;Array**data;};
// 0x0000000140D33430
void sub_0000000140D33430(Owner*self){if(self->data){for(unsigned long long i=0;i<self->count;++i){auto node=self->data[i];while(node){auto next=node->next;node->~Array();sub_0000000140BB4BD0()->Free(node);node=next;}}auto data=self->data;sub_0000000140BB4BD0()->Free(data);self->data=nullptr;}}
