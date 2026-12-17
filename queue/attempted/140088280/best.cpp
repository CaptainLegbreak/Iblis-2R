// iblis: std:c++17
#include <new>
#include <utility>
#include <memory>
using Size=unsigned long long;
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,Size); // 0x000000014005CDA0
struct String_140035890{char*data;Size size;Size capacity:63;Size local:1;char buffer[16];String_140035890(String_140035890&&other){if(!other.local){local=0;data=other.data;size=other.size;capacity=other.capacity;other.data=other.buffer;other.size=0;other.capacity=15;other.local=1;other.data[0]=0;}else sub_000000014005CDA0(this,other.data,other.size);}};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_88280;struct AllocatorTable_88280{void(*slot0)();void*(*allocate)(Allocator_88280*,Size,Size);};struct Allocator_88280{AllocatorTable_88280*table;};
struct Array_88280{String_140035890*data;Size size;Size capacity:63;Size notOwned:1;};
// 0x0000000140088280
void sub_0000000140088280(Array_88280*self,Array_88280*source){
 if(!source->notOwned){self->notOwned=0;self->data=source->data;self->size=source->size;self->capacity=source->capacity;source->capacity=0;source->data=nullptr;source->size=0;return;}
 self->size=0;auto first=source->data;auto last=first+source->size;Size count=last-first;
 if(count>self->capacity || !self->notOwned){auto allocator=reinterpret_cast<Allocator_88280*>(sub_0000000140BB4BD0());auto allocate=allocator->table->allocate;self->data=static_cast<String_140035890*>(allocate(allocator,count*sizeof(String_140035890),16));self->capacity=count;self->notOwned=0;}
 auto out=self->data;std::uninitialized_copy(std::make_move_iterator(first),std::make_move_iterator(last),out);self->size=count;
}





