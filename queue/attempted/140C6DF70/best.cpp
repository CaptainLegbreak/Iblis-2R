#include <new>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern const char g_00000001417320E0[]; // 0x00000001417320E0
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator_140C6DF70(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct Child_140C6DF70{static void* operator new(unsigned long long size,const std::nothrow_t&) noexcept{return GetAllocator_140C6DF70()->Allocate(size,16);}const void* vtable;int kind;void* p10;void* p18;void* p20;int n28;void* p30;Child_140C6DF70():vtable(g_00000001417320E0),kind(13),p10(nullptr),p18(nullptr),p20(nullptr),n28(0),p30(nullptr){}void Destroy(){((void(*)(Child_140C6DF70*,int))(*(void***)this)[0])(this,1);}};
void sub_0000000140C21DF0(void*,int); // 0x0000000140C21DF0
struct Object_140C6DF70{char unknown[0x40];Child_140C6DF70* child;bool enabled;char gap49[0x17];bool pending;};
// Inferred child replacement through the existing allocator/vtable, publishing new pointer before deleting old.
// 0x0000000140C6DF70
void sub_0000000140C6DF70(Object_140C6DF70* self,void* state){sub_0000000140C21DF0(state,2);auto child=new(std::nothrow)Child_140C6DF70();auto old=self->child;self->child=child;if(old)old->Destroy();}

