#include <intrin.h>
// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct CallableBase{virtual ~CallableBase();};
// non-original: explicit48B tagged-storage view models the observed inline/heap callable destruction protocol.
struct Callable{unsigned long long tag;char payload[40];CallableBase*Get(){if(tag&1){
// non-original: zero-code boundary preserves the observed branch before decoding the heap pointer.
_ReadWriteBarrier();return reinterpret_cast<CallableBase*>(tag&~1ull);}return reinterpret_cast<CallableBase*>(this);}void Clear(){auto value=Get();if(value){value->~CallableBase();if(tag&1){auto allocator=sub_0000000140B3AC60();auto free=allocator->pVtbl->Free;free(allocator,Get());}tag=1;}}};
struct Array{Callable*data;unsigned long long size;long long capacity;};
// 0x0000000140244AF0
void sub_0000000140244AF0(Array*array){for(auto p=array->data,end=p+array->size;p!=end;++p)p->Clear();if(array->capacity>=0){auto data=array->data;auto allocator=sub_0000000140B3AC60();allocator->pVtbl->Free(allocator,data);array->data=nullptr;}}
