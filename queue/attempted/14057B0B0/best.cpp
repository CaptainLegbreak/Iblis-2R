// iblis: std:c++17
#include <memory>
using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
static inline void*Allocate(U64 bytes){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());auto fn=a->table->allocate;return fn(a,bytes,16);}static inline void Free(void*data){auto a=reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());a->table->free(a,data);}
// non-original observed allocator-slot ABI view, canonical accessor retained.
#include <atomic>
#include <new>
struct WeakControl_57B0B0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void ReleaseWeak();unsigned strong;std::atomic<unsigned>weak;};
struct Weak_57B0B0{U64 value;WeakControl_57B0B0*control;Weak_57B0B0(Weak_57B0B0&&source):value(source.value),control(source.control){source.control=nullptr;}~Weak_57B0B0(){auto ptr=control;if(ptr&&ptr->weak.fetch_sub(1)==1)ptr->ReleaseWeak();}};
struct Span_57B0B0{float a,b,c,d;};struct Record_57B0B0{Weak_57B0B0 weak;U64 value;Span_57B0B0 span;unsigned last;Record_57B0B0(Record_57B0B0&&source):weak(static_cast<Weak_57B0B0&&>(source.weak)),value(source.value),span(source.span),last(source.last){}};
struct Array_57B0B0{Record_57B0B0*data;U64 size,capacity:63,notOwned:1;};
extern Array_57B0B0 g_0000000141E169A8; // 0x0000000141E169A8
static inline void Destroy_57B0B0(Record_57B0B0*first,Record_57B0B0*last){for(;first!=last;++first)first->~Record_57B0B0();}
// non-original observed48B record/global array and weak-control views. Actual nested move and later destruction are separate phases.
// 0x000000014057B0B0
void sub_000000014057B0B0(void*,U64 required){auto&array=g_0000000141E169A8;if(required>array.capacity){U64 capacity=array.capacity+(array.capacity>>1);if(capacity<required)capacity=required;array.capacity=capacity;auto data=static_cast<Record_57B0B0*>(Allocate(capacity*sizeof(Record_57B0B0)));{auto first=array.data;auto last=first+array.size;std::uninitialized_move(first,last,data);}Destroy_57B0B0(array.data,array.data+array.size);if(!array.notOwned){auto old=array.data;Free(old);}array.data=data;array.notOwned=0;}}
