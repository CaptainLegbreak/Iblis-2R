struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Array_140A48FC0{void**data;unsigned long long count;unsigned long long capacity;};
// non-original: unsigned element-count/range-difference view preserves observed size arithmetic; inferred owning pointer-array copy-constructor view.
// 0x140A48FC0
Array_140A48FC0*sub_0000000140A48FC0(Array_140A48FC0*d,const Array_140A48FC0*s){d->data=0;d->count=0;d->capacity=0;auto first=s->data;auto last=first+s->count;auto count=last-first;auto a=sub_0000000140BB4BD0();auto out=(void**)a->Allocate(count*8,16);d->data=out;d->capacity=(unsigned long long)count&0x7fffffffffffffffull;for(;first!=last;++first,++out)*out=*first;d->count=count;return d;}





