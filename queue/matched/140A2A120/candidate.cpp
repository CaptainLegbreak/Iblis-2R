struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Resource_140A2A120{virtual void Slot0();virtual void Slot1();virtual void Release();};
struct Block_140A2A120{void*data;unsigned long long count;long long capacity;~Block_140A2A120(){if(capacity>=0){auto memory=data;auto a=sub_0000000140BB4BD0();a->Free(memory);data=nullptr;}}};
struct Item_140A2A120{void*pad;Resource_140A2A120*resource;void*gap;Block_140A2A120 first,second;};struct Owner_140A2A120{char pad[16];IAllocator_415AEB00*allocator;};
// non-original: inferred resource release and two owning block destructor views.
// 0x140A2A120
void sub_0000000140A2A120(Owner_140A2A120*owner,Item_140A2A120*item){if(item){if(item->resource){item->resource->Release();item->resource=nullptr;}auto allocator=owner->allocator;item->second.~Block_140A2A120();item->first.~Block_140A2A120();allocator->Free(item);}}

