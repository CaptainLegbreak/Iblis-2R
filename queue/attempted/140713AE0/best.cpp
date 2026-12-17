#include <string.h>
#include <new>
struct IAllocator{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator{const void*pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator*g_0000000141F2E780; // 0x0000000141F2E780
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650*g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_0000000141751010[]; // 0x0000000141751010
struct Base_713AE0{const void*vtable;void*zero8;Base_713AE0():vtable(g_0000000141751010),zero8(nullptr){}};
struct Text_713AE0{void*zero;ProtoString_1413B9650*value;Text_713AE0(){sub_0000000140713320();zero=nullptr;value=g_0000000141DEAF58;}};
struct Child_713AE0:Base_713AE0{Text_713AE0 text;void*zero20;unsigned short zero28;unsigned char zero2A;Child_713AE0():text(),zero20(nullptr),zero28(0),zero2A(0){}};
struct Owner_713AE0{char pad0[16];unsigned int flags;char pad14[0x5C];Child_713AE0*child;};
// Non-original inferred base/text construction boundaries and lazy child prefix and constructor; allocation extent48B matches observed request.
// 0x0000000140713AE0
Child_713AE0*sub_0000000140713AE0(Owner_713AE0*p){p->flags|=0x800;if(p->child)return p->child;{auto a=g_0000000141F2E780;if(!a){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;a=(IAllocator*)&g_0000000141F2E6B8;g_0000000141F2E780=a;}void*memory=a->Allocate(sizeof(Child_713AE0),16);if(memory){auto data=new(memory)Child_713AE0();p->child=data;return data;}p->child=nullptr;return nullptr;}}
