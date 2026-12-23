// non-original: explicit physical allocator entry call and qualified size snapshot model observed virtual dispatch and reload order.
struct IAllocator_415AEB00{virtual void S0();virtual void* Allocate(long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
using AllocHook_14076D540=void*(*)(int,int,const char*,int,const char*);using FreeHook_14076D490=void(*)(void*);
extern AllocHook_14076D540 g_0000000141EF8698; // 0x0000000141EF8698
extern FreeHook_14076D490 g_0000000141EF86A0; // 0x0000000141EF86A0
// iblis: differs FreeHook_14076D490 is exactly the canonical void(*)(void*) function-pointer alias; alias spelling retained for marker parsing.
struct Buffer{void*data;unsigned long long unknown;int size,capacity;};
// 0x0000000140791670
void sub_0000000140791670(Buffer*self){if(self->size>self->capacity){auto freeHook=g_0000000141EF86A0;auto data=self->data;if(freeHook)freeHook(data);else sub_0000000140BB4BD0()->Free(data);int requested=*reinterpret_cast<volatile const int*>(&self->size);auto allocate=g_0000000141EF8698;int capacity=(requested>>1)+self->size;self->capacity=capacity;if(allocate)self->data=allocate(capacity,16,"",0,"");else {auto allocator=sub_0000000140BB4BD0();using Entry=void*(*)(IAllocator_415AEB00*,long long,unsigned long long);auto entry=reinterpret_cast<Entry>((*reinterpret_cast<void***>(allocator))[1]);self->data=entry(allocator,capacity,16);}}}

