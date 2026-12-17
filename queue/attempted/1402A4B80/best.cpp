#include <new>
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record{unsigned char bytes[24];};struct Array{Record*data;unsigned long long size;union{unsigned long long raw;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};void Assign(Array&source);};
inline Record* CopyRange(Record*first,Record*last,Record*out){for(;first!=last;++first,++out)new(out)Record(*first);return out;}
inline void Array::Assign(Array&source){auto other=&source;if(!other->notOwned){this->notOwned=0;this->data=other->data;this->size=other->size;this->capacity=other->capacity;other->data=nullptr;other->size=0;other->capacity=0;}else{this->size=0;auto first=other->data,end=first+other->size;auto count=end-first;if(static_cast<unsigned long long>(count)>this->capacity||!this->notOwned){auto a=sub_0000000140BB4BD0();auto alloc=a->pVtbl->Alloc;this->data=static_cast<Record*>(alloc(a,count*sizeof(Record),16));
// Explicit tagged-capacity view: this newly allocated storage is owned.
this->raw=static_cast<unsigned long long>(count)&0x7fffffffffffffffull;}CopyRange(first,end,this->data);this->size=count;}}
// 0x00000001402A4B80
void sub_00000001402A4B80(Array*self,Array*source){self->Assign(*source);}
