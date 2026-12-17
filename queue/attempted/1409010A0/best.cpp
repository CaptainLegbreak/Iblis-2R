#include <new>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_9010A0{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
using Value_9010A0=void*;
struct Array_9010A0{Value_9010A0*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
inline void Reserve_9010A0(Array_9010A0*p,unsigned long long required){if(required>p->capacity){auto capacity=(p->capacity>>1)+p->capacity;if(capacity<required)capacity=required;p->capacity=capacity;auto allocator=(Allocator_9010A0*)sub_0000000140BB4BD0();auto data=(Value_9010A0*)allocator->Allocate(capacity*sizeof(Value_9010A0),16);auto first=p->data;auto last=first+p->size;auto out=data;while(first!=last){new(out)Value_9010A0(*first);++first;++out;}if(!p->notOwned){auto old=p->data;((Allocator_9010A0*)sub_0000000140BB4BD0())->Free(old);}p->notOwned=0;p->data=data;}}
inline void Append_9010A0(Array_9010A0*p,const Value_9010A0&value){auto data=p->data;auto index=(unsigned long long)((long long)((unsigned long long)&value-(unsigned long long)data)>>3);if(p->size==p->capacity)Reserve_9010A0(p,p->size+1);auto out=p->data+p->size;if(index<p->size)new(out)Value_9010A0(p->data[index]);else new(out)Value_9010A0(value);++p->size;}
struct Owner_9010A0{void*lock;char pad8[0x818];Array_9010A0 values;};
// Non-original locked pointer-array append with actual by-value parameter home passed by reference to generic Append. Integer-address index preserves native signed delta/shift alias handling without subtracting unrelated C++ pointers. Explicit virtual allocator prefix follows actual slot1/slot4 call ABI.
// 0x00000001409010A0
void sub_00000001409010A0(Owner_9010A0*p,Value_9010A0 value){AcquireSRWLockExclusive(&p->lock);Append_9010A0(&p->values,value);ReleaseSRWLockExclusive(&p->lock);}
