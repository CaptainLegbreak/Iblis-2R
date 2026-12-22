using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocatorTable{void*slot0;void*(*Allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*Free)(Allocator*,void*);};struct Allocator{AllocatorTable*table;};
#include <new>
#include <string.h>
struct Record{unsigned long long a[3];};
inline Record* Assign(const Record*first,const Record*last,Record*out){auto count=last-first;memcpy(out,first,count*sizeof(Record));return out+count;}
inline void Construct(const Record*first,const Record*last,Record*out){for(;first!=last;++first,++out)new(out)Record(*first);}
struct Array{Record*data;U64 size,capacity;Array&sub_00000001402C84B0(const Array&);};
// A growable array of 24-byte records: copy assignment. Reuses the storage when it is big enough (the top bit of the
// capacity marks storage the array does not own), otherwise allocates a new block.
// 0x00000001402C84B0
Array&Array::sub_00000001402C84B0(const Array&other){if(this!=&other){auto next=other.size;if(next<=size){Assign(other.data,other.data+next,data);size=other.size;}else if(next<=(capacity&0x7fffffffffffffffull)){auto out=Assign(other.data,other.data+size,data);Construct(other.data+size,other.data+other.size,out);size=other.size;}else{if((long long)capacity>=0){auto old=data;auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->Free(a,old);data=nullptr;next=other.size;}auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto allocate=a->table->Allocate;auto fresh=static_cast<Record*>(allocate(a,next*sizeof(Record),16));Construct(other.data,other.data+other.size,fresh);size=other.size;auto newCapacity=other.size&0x7fffffffffffffffull;data=fresh;capacity=newCapacity;}}return*this;}
