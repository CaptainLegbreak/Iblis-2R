struct IAllocator_415AEB00;
struct AllocatorVtbl_140084A20 {void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};
struct IAllocator_415AEB00 {AllocatorVtbl_140084A20* pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Element_140084A20 {unsigned long long value;};
struct Array_140084A20 {Element_140084A20* data;unsigned long long count,capacity:63,notOwned:1;};
// Copies an element range into newly owned storage.
// 0x0000000140084A20
Array_140084A20* sub_0000000140084A20(Array_140084A20* p,const Array_140084A20* q){p->data=nullptr;p->count=0;p->capacity=0;p->notOwned=0;auto first=q->data,last=first+q->count;unsigned long long count=last-first;auto allocator=sub_0000000140B3AC60();auto allocate=allocator->pVtbl->Allocate;p->data=(Element_140084A20*)allocate(allocator,count*8,16);p->capacity=count;p->notOwned=0;auto out=p->data;for(;first!=last;++first,++out)*out=*first;p->count=count;return p;}
