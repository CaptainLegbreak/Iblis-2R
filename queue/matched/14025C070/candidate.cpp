#include <new>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x140B3AC60
struct Allocator;struct AllocatorTable{void*slot0;void*(*Allocate)(Allocator*,U64,U64);};struct Allocator{AllocatorTable*table;};
// non-original allocator physical Allocate slot view retains canonical accessor.
#include <atomic>
struct Control{virtual void S0();virtual void S1();virtual void Destroy();virtual void Delete();std::atomic<int> strong,weak;};
struct Ref{void*object;Control*control;Ref(Ref&&s):object(s.object),control(s.control){s.object=nullptr;s.control=nullptr;}~Ref(){auto counter=control;if(counter&&counter->strong.fetch_sub(1,std::memory_order_acq_rel)==1){counter->Destroy();if(counter->weak.fetch_sub(1,std::memory_order_acq_rel)==1)counter->Delete();}}};
struct Array{Ref*data;U64 size;U64 capacity:63;U64 notOwned:1;};
inline void Destroy(Ref*first,Ref*last){for(;first!=last;++first)first->~Ref();}
inline void Move(Ref*first,Ref*last,Ref*out){for(;first!=last;++first,++out)new(out)Ref(static_cast<Ref&&>(*first));}
// 0x14025C070
void sub_000000014025C070(Array*self,U64 required){if(required>self->capacity){U64 next=(self->capacity>>1)+self->capacity;if(next<required)next=required;self->capacity=next;auto a=reinterpret_cast<Allocator*>(sub_0000000140B3AC60());auto allocate=a->table->Allocate;auto fresh=static_cast<Ref*>(allocate(a,next*sizeof(Ref),16));Move(self->data,self->data+self->size,fresh);Destroy(self->data,self->data+self->size);if(!self->notOwned){auto old=self->data;sub_0000000140B3AC60()->Free(old);}self->data=fresh;self->notOwned=0;}}
