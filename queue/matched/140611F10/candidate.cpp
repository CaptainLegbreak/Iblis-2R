struct String_1400357E0{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original observed allocator function-table ABI and destination array prefix.
struct AllocateTable_6818C0{void* slot0;void*(*Allocate)(void*,unsigned long long,unsigned long long);};
struct Allocator_6818C0{AllocateTable_6818C0* table;};
struct Array_6818C0{String_1400357E0* data;unsigned long long size,capacity;};
// Constructs strings from a source range, retaining only reusable inline storage when sufficiently large.
// 0x0000000140611F10
void sub_0000000140611F10(Array_6818C0* p,const String_1400357E0* begin,const String_1400357E0* end){unsigned long long count=end-begin;const unsigned long long mask=0x7fffffffffffffffull;unsigned long long capacity=p->capacity;if(count>(capacity&mask)||(long long)capacity>=0){auto a=(Allocator_6818C0*)sub_0000000140B3AC60();auto allocate=a->table->Allocate;p->data=(String_1400357E0*)allocate(a,count*40,16);p->capacity=count&mask;}String_1400357E0* out=p->data;while(begin!=end){sub_000000014005CDB0(out,begin->pData,begin->nSize);++out;++begin;}p->size=count;}
