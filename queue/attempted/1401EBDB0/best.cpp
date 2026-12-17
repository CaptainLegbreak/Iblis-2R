struct IAllocator_415AEB00;
struct AllocatorVtbl_1401EBDB0 {void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned long long,unsigned long long);};
struct IAllocator_415AEB00 {AllocatorVtbl_1401EBDB0* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Element_1401EBDB0 {unsigned long long value;};
struct Array_1401EBDB0 {Element_1401EBDB0* data;unsigned long long count,capacity:63,notOwned:1;};
inline void CopyRange_1401EBDB0(Array_1401EBDB0* p,Element_1401EBDB0* first,Element_1401EBDB0* last){unsigned long long count=last-first;if(count>p->capacity || !p->notOwned){auto a=sub_0000000140BB4BD0();auto allocate=a->pVtbl->Allocate;p->data=(Element_1401EBDB0*)allocate(a,count*8,16);p->capacity=count;p->notOwned=0;}auto out=p->data;for(;first!=last;++first,++out)*out=*first;p->count=count;}
// Adopts owned storage or copies a borrowed range into suitable destination storage.
// 0x00000001401EBDB0
void sub_00000001401EBDB0(Array_1401EBDB0* p,Array_1401EBDB0* q){if(!q->notOwned){p->notOwned=0;p->data=q->data;p->count=q->count;p->capacity=q->capacity;q->data=nullptr;q->count=0;q->capacity=0;}else{p->count=0;CopyRange_1401EBDB0(p,q->data,q->data+q->count);}}
