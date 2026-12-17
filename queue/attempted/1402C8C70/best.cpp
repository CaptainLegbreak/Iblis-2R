// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object{unsigned char first,second;unsigned short pad;unsigned id;unsigned long long*data;unsigned long long size;union{unsigned long long raw;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};unsigned long long local[6];};
// 0x00000001402C8C70
Object* sub_00000001402C8C70(Object*self,Object*source){self->first=source->first;self->second=source->second;self->id=source->id;self->size=0;self->data=self->local;self->raw=0x8000000000000006ull;auto first=source->data;if(!source->notOwned){self->notOwned=0;self->data=first;self->size=source->size;self->capacity=source->capacity;source->data=nullptr;source->size=0;source->capacity=0;}else{auto end=first+source->size;auto count=end-first;if(static_cast<unsigned long long>(count)>6){auto a=sub_0000000140BB4BD0();auto alloc=a->pVtbl->Alloc;self->data=static_cast<unsigned long long*>(alloc(a,count*sizeof(unsigned long long),16));
// Tagged-capacity whole-word view makes the new heap allocation owned.
self->raw=static_cast<unsigned long long>(count)&0x7fffffffffffffffull;}if(first!=end){
// Non-original unsigned-address displacement models the observed relative-copy loop without arithmetic on unrelated C++ pointers.
auto delta=reinterpret_cast<unsigned __int64>(self->data)-reinterpret_cast<unsigned __int64>(first);for(;first!=end;++first)*reinterpret_cast<unsigned long long*>(reinterpret_cast<unsigned __int64>(first)+delta)=*first;}self->size=count;}return self;}
