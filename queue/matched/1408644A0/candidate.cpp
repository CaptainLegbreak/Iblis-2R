#include "D2R/Allocator.h"
struct GlobalAllocator_140534510{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern void** g_0000000141C1DCD0; // 0x0000000141C1DCD0
struct Object_1408662E0;
void sub_00000001408662E0(Object_1408662E0*); // 0x00000001408662E0
struct Element_1408644A0{char data[0x68];};struct Array_1408644A0{Element_1408644A0*p;unsigned long long n;long long cap;};
// 0x00000001408644A0
Array_1408644A0* sub_00000001408644A0(Array_1408644A0*a){auto end=a->p+a->n;for(auto p=a->p;p!=end;++p)sub_00000001408662E0(reinterpret_cast<Object_1408662E0*>(p));if(a->cap>=0){if(a->p)reinterpret_cast<GlobalAllocator_140534510*>(&g_0000000141C1DCD0)->Free(a->p);a->p=nullptr;}GetAllocator()->Free(a);return a;}
