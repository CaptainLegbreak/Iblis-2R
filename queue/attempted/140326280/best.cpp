#include <atomic>
#include <new>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Control {void* vtable;std::atomic<int> strong;};
struct Handle {void* pointer;Control* control;Handle(const Handle& other):pointer(other.pointer),control(other.control){if(control){int value=control->strong.load(std::memory_order_relaxed);while(value&&!control->strong.compare_exchange_weak(value,value+1)){}if(!value)pointer=nullptr;}}};
struct Array {Handle* data;unsigned long long size,capacity;};
// Copies handles, attempting a strong-reference increment for each non-null control.
// 0x0000000140326280
Array* sub_0000000140326280(Array* self,const Array* other){self->data=nullptr;self->size=0;self->capacity=0;auto first=other->data;auto last=first+other->size;auto count=last-first;auto allocation=sub_0000000140BB4BD0()->Alloc(count*sizeof(Handle),16);self->data=static_cast<Handle*>(allocation);self->capacity=count&0x7fffffffffffffffull;auto destination=self->data;while(first!=last){new(destination) Handle(*first);++destination;++first;}self->size=count;return self;}
