#include <new>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator_141145BF0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct Table_141145BF0{unsigned long long capacity,count;void* data;float scale;Table_141145BF0(){capacity=8;data=nullptr;count=0;scale=1.f;}};
struct Child_141145BF0{Table_141145BF0 first,second,third;static void* operator new(unsigned long long size,const std::nothrow_t&) noexcept{return GetAllocator_141145BF0()->Allocate(size,16);}};
struct Object_141145BF0{Child_141145BF0* child;};
// Inferred owning composite constructor with three32B default hash-table members.
// 0x0000000141145BF0
Object_141145BF0* sub_0000000141145BF0(Object_141145BF0* self){self->child=new(std::nothrow)Child_141145BF0;return self;}


