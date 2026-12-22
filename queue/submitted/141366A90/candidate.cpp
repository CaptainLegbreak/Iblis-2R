#include <cstring>
#include <cstdint>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern const char g_0000000141806500[]; // 0x0000000141806500
struct String{char* data;unsigned long long size;long long capacity;char local[16];String():data(local),size(0){static_cast<volatile long long&>(capacity)=0x800000000000000Full;local[0]=0;}};
struct Value{const void* vptr;String text;union{long long raw;int kind;};int count;Value():vptr(g_0000000141806500),raw(0){}~Value(){vptr=g_0000000141806500;if(text.capacity>=0){auto data=text.data;sub_0000000140BB4BD0()->Free(data);}}};
struct Source_141366A90{char unknown[0x38];int count;};
struct Callable{virtual void Slot0();virtual void Invoke(void**,Value*);};
// non-original: selected capacity store preserves scalar construction representation; low-byte tag view keeps the actual predicate width.
// Inferred tagged callable evaluation into default String-bearingvalue with the source's count and separate output word.
// 0x0000000141366A90
void sub_0000000141366A90(void*,const Source_141366A90* source,std::uintptr_t* storage){void* out=nullptr;Value value;value.kind=1;value.count=source->count;auto callable=(*reinterpret_cast<const unsigned char*>(storage)&1)?reinterpret_cast<Callable*>(*storage&~std::uintptr_t(1)):reinterpret_cast<Callable*>(storage);callable->Invoke(&out,&value);}
