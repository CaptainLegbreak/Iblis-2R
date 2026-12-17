#include <cstring>
struct D2Interface1415D45B0Strc{virtual void a();virtual void* Allocate(unsigned long long,unsigned long long);virtual void c();virtual void d();virtual void Free(void*);};
extern D2Interface1415D45B0Strc* g_0000000141E5AD80; // 0x0000000141E5AD80
extern void* g_0000000141E5AD88; // 0x0000000141E5AD88
extern unsigned g_0000000141E5AD90; // 0x0000000141E5AD90
extern unsigned g_0000000141E5AD94; // 0x0000000141E5AD94
inline unsigned CapacityFor_140C9FBA0(unsigned required){unsigned capacity=g_0000000141E5AD94+(g_0000000141E5AD94>>1);if(required>capacity)capacity=required;return capacity<8?8:capacity;}
inline void* AllocateEntries_140C9FBA0(unsigned count){return g_0000000141E5AD80->Allocate((unsigned long long)count*8,4);}
// Inferred global8B-entry capacity growth, lower bound8, existing live entries copied before free.
// 0x0000000140C9FBA0
void sub_0000000140C9FBA0(void*,unsigned required){if(required>g_0000000141E5AD94){unsigned capacity=CapacityFor_140C9FBA0(required);auto data=AllocateEntries_140C9FBA0(capacity);unsigned long long count=g_0000000141E5AD90;if(count)memcpy(data,g_0000000141E5AD88,count*8);g_0000000141E5AD80->Free(g_0000000141E5AD88);g_0000000141E5AD88=data;g_0000000141E5AD94=capacity;}}
