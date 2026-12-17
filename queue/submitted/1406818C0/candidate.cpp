struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Non-original observed allocator function-table ABI and destination array prefix.
struct AllocateTable_6818C0{void* slot0;void*(*Allocate)(void*,unsigned long long,unsigned long long);};
struct Allocator_6818C0{AllocateTable_6818C0* table;};
struct Array_6818C0{String_140035890* data;unsigned long long size,capacity;};
// Constructs strings from a source range, retaining only reusable inline storage when sufficiently large.
// 0x00000001406818C0
void sub_00000001406818C0(Array_6818C0* p,const String_140035890* begin,const String_140035890* end){unsigned long long count=end-begin;const unsigned long long mask=0x7fffffffffffffffull;unsigned long long capacity=p->capacity;if(count>(capacity&mask)||(long long)capacity>=0){auto a=(Allocator_6818C0*)sub_0000000140BB4BD0();auto allocate=a->table->Allocate;p->data=(String_140035890*)allocate(a,count*40,16);p->capacity=count&mask;}String_140035890* out=p->data;while(begin!=end){sub_000000014005CDA0(out,begin->pData,begin->nSize);++out;++begin;}p->size=count;}
