#include "D2R/Allocator.h"
#include <new>

extern const char g_0000000141732A70[]; // 0x0000000141732A70
struct D2Object140D60240Strc;
void sub_0000000140D60240(D2Object140D60240Strc*); // 0x0000000140D60240
struct Control_140D63B60{const void*vtbl;int uses,weaks;void*p;void(*deleter)(D2Object140D60240Strc*);Control_140D63B60(void*v):vtbl(g_0000000141732A70),uses(1),weaks(1),p(v),deleter(sub_0000000140D60240){}};
struct Shared_140D63B60{void*p;Control_140D63B60*c;};
// 0x0000000140D63B60
Shared_140D63B60* sub_0000000140D63B60(Shared_140D63B60*self,void*p){self->p=p;auto memory=GetAllocator()->Allocate(sizeof(Control_140D63B60),16);self->c=memory?new(memory)Control_140D63B60(p):nullptr;return self;}
