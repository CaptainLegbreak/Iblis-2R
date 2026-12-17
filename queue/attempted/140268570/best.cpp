// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// non-original: opaque twelve-byte record model; the operation only copies its object representation.
struct Record{unsigned char bytes[12];};struct Array{Record*data;unsigned long long size;unsigned long long tag;Array(Array&&);};
// 0x0000000140268570
Array::Array(Array&& other):data(nullptr),size(0),tag(0){auto self=this;auto source=&other;auto first=source->data;if(static_cast<long long>(source->tag)>=0){self->data=first;self->size=source->size;self->tag=source->tag&0x7fffffffffffffffull;source->tag&=0x8000000000000000ull;source->data=nullptr;source->size=0;}else{auto end=first+source->size;unsigned long long count=end-first;auto allocator=sub_0000000140BB4BD0();auto data=static_cast<Record*>(allocator->pVtbl->Alloc(allocator,count*sizeof(Record),16));self->data=data;self->tag=count&0x7fffffffffffffffull;while(first!=end){*data=*first;++data;++first;}self->size=count;}}
