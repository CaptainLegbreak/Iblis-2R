// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
#include <new>
#include <cstring>
struct Record{unsigned char bytes[44];Record(const Record&other){std::memcpy(bytes,other.bytes,44);}};struct Array{Record*data;unsigned long long size;union{unsigned long long raw;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};Array(Array&&source);};
inline Array::Array(Array&&source){auto other=&source;this->data=nullptr;this->size=0;this->capacity=0;this->notOwned=0;auto first=other->data;if(!other->notOwned){this->data=first;this->size=other->size;this->capacity=other->capacity;other->data=nullptr;other->size=0;other->capacity=0;}else{auto end=first+other->size;auto count=end-first;auto a=sub_0000000140BB4BD0();auto alloc=a->pVtbl->Alloc;auto out=static_cast<Record*>(alloc(a,count*sizeof(Record),16));this->data=out;// Labelled tagged-capacity whole-word assignment makes the new allocation owned.
this->raw=static_cast<unsigned long long>(count)&0x7fffffffffffffffull;for(;first!=end;++first,++out)new(out)Record(*first);this->size=count;}}
// 0x00000001402A5560
Array* sub_00000001402A5560(Array*self,Array*source){return new(self)Array(static_cast<Array&&>(*source));}
