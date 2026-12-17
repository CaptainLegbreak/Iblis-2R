struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Non-original observed allocator prefix; slot10 reallocates an existing allocation.
struct Reallocator_B2A000{virtual void Slot0();virtual void Slot1();virtual void* Resize(void*,unsigned long long,unsigned long long);};
struct Array_B2A000{unsigned int count,padding04;int* data;unsigned int capacity,padding14,flags;};
// Assigns integer contents and copies flags, retaining the destination when self-assigned.
// 0x0000000140B2A000
Array_B2A000* sub_0000000140B2A000(Array_B2A000* p,const Array_B2A000* other){if(p!=other){const int* source=other->data;long long count=other->count;if((unsigned int)count!=p->count){p->capacity=(unsigned int)count;if(p->data||(unsigned int)count){p->data=(int*)((Reallocator_B2A000*)sub_0000000140BB4BD0())->Resize(p->data,count<<2,16);}}if((unsigned int)count){unsigned long long offset=0;unsigned long long remaining=count;do{*(int*)((char*)p->data+offset)=*(const int*)((const char*)source+offset);offset+=4;}while(--remaining);}p->count=(unsigned int)count;}p->flags=other->flags;return p;}






