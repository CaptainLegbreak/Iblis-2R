#include <new>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
inline IAllocator* GetAllocator_1410C15B0(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
struct Table_1410C15B0{unsigned long long capacity,count;void* data;float scale;Table_1410C15B0(){capacity=8;data=nullptr;count=0;scale=1.f;}};
struct Child_1410C15B0{Table_1410C15B0 first,second,third;static void* operator new(unsigned long long size,const std::nothrow_t&) noexcept{return GetAllocator_1410C15B0()->Allocate(size,16);}};
struct Object_1410C15B0{Child_1410C15B0* child;};
// Inferred owning composite constructor with three32B default hash-table members.
// 0x00000001410C15B0
Object_1410C15B0* sub_00000001410C15B0(Object_1410C15B0* self){self->child=new(std::nothrow)Child_1410C15B0;return self;}


