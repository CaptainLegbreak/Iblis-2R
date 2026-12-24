// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_99CE20{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Value_99CE20{unsigned int tag;void*value;Value_99CE20(){}Value_99CE20&operator=(const Value_99CE20&other){tag=other.tag;value=other.value;return *this;}};
struct Array_99CE20{Value_99CE20*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;Value_99CE20&operator[](unsigned long long i){return data[i];}};
inline void Reserve_99CE20(Array_99CE20*p,unsigned long long required){if(required>p->capacity){auto capacity=(p->capacity>>1)+p->capacity;if(capacity<required)capacity=required;p->capacity=capacity;auto allocator=(Allocator_99CE20*)sub_0000000140B3AC60();auto data=(Value_99CE20*)allocator->Allocate(capacity*16,16);auto out=data;auto first=p->data;auto last=first+p->size;while(first!=last){new(out)Value_99CE20;*out=*first;++out;++first;}if(!p->notOwned){auto old=p->data;((Allocator_99CE20*)sub_0000000140B3AC60())->Free(old);}p->notOwned=0;p->data=data;}}
// non-original: begin the destination Value lifetime before memberwise assignment; no value is read before its corresponding source assignment.
// Non-original inferred typed array copy append. Only observed tag and pointer members are copied; implicit padding is not an invented payload. Integer address index handles external source pointers without unrelated-object pointer subtraction.
// 0x000000014092A1E0
void sub_000000014092A1E0(Array_99CE20*p,const Value_99CE20*source){auto index=(unsigned long long)((long long)((unsigned long long)source-(unsigned long long)p->data)>>4);auto capacity=p->capacity;if(p->size==capacity)Reserve_99CE20(p,capacity+1);auto out=p->data+p->size;new(out)Value_99CE20;if(index<p->size)*out=(*p)[index];else *out=*source;++p->size;}

