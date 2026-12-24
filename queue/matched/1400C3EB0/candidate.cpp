// iblis: std:c++17
using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct EngineAllocator{virtual void S0();virtual void*Allocate(U64,U64);virtual void S2();virtual void S3();virtual void Free(void*);};
// non-original: actual allocator virtual-slot ABI view retains canonical accessor declaration. C++17 preserves the observed receiver-before-arguments virtual-call order; Reserve forceinline models the visible LTCG body.
#include <new>
struct Storage_14006E5A0{U64 aWords[5];};
Storage_14006E5A0*sub_000000014006E5A0(Storage_14006E5A0*,Storage_14006E5A0*); // 0x000000014006E5A0
// iblis: differs Uses actual verified0781C0 Storage* result/prefix parameters; older void(u64*,constu64*) declarations erase this same40B copy ABI.
U64*sub_000000014007FF80(U64*,const U64*); // 0x000000014007FF80
// iblis: differs Actual verified08F8C0 returns destination pointer; prior void declarations ignore that real result.
union Tagged14005F1C0{unsigned char bHeap:1;U64 nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Target{virtual void Destroy(int);};
struct Callback:Storage_14006E5A0{Callback(const Callback&source){aWords[0]=1;sub_000000014006E5A0(this,const_cast<Callback*>(&source));}Callback(Callback&&source){aWords[0]=1;sub_000000014007FF80(aWords,source.aWords);}~Callback(){auto target=(*reinterpret_cast<unsigned char*>(this)&1)?reinterpret_cast<Target*>(aWords[0]&~1ull):reinterpret_cast<Target*>(this);if(target){target->Destroy(0);sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));}}};
struct Record{Callback callback;U64 value;};
inline void DestroyRange(Record*first,Record*last){for(;first!=last;++first)first->~Record();}
struct Array{Record*data;U64 size;U64 capacity:63;U64 notOwned:1;__forceinline void Reserve(U64 required){if(required>capacity){U64 next=(capacity>>1)+capacity;if(next<required)next=required;capacity=next;auto allocator=reinterpret_cast<EngineAllocator*>(sub_0000000140B3AC60());auto fresh=static_cast<Record*>(allocator->Allocate(next*sizeof(Record),16));auto dest=fresh;auto first=data;auto last=first+size;for(;first!=last;++dest,++first)new(dest)Record(static_cast<Record&&>(*first));DestroyRange(data,data+size);if(!notOwned){auto old=data;reinterpret_cast<EngineAllocator*>(sub_0000000140B3AC60())->Free(old);}data=fresh;notOwned=0;}}};
// 0x00000001400C3EB0
void sub_00000001400C3EB0(Array*self,const Record*source){auto index=source-self->data;if(self->size==self->capacity)self->Reserve(self->capacity+1);auto slot=self->data+self->size;if((U64)index<self->size)new(slot)Record(self->data[index]);else new(slot)Record(*source);++self->size;}
