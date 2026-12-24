#include "D2R/Allocator.h"
#include <new>

extern const char g_00000001416461E8[]; // 0x00000001416461E8
struct D2Object140CDBFE0Strc;
void sub_0000000140CDBFE0(D2Object140CDBFE0Strc*); // 0x0000000140CDBFE0
struct Control_140CDF900{const void*vtbl;int uses,weaks;void*p;void(*deleter)(D2Object140CDBFE0Strc*);Control_140CDF900(void*v):vtbl(g_00000001416461E8),uses(1),weaks(1),p(v),deleter(sub_0000000140CDBFE0){}};
struct Shared_140CDF900{void*p;Control_140CDF900*c;};
// 0x0000000140CDF900
Shared_140CDF900* sub_0000000140CDF900(Shared_140CDF900*self,void*p){self->p=p;auto memory=GetAllocator()->Allocate(sizeof(Control_140CDF900),16);self->c=memory?new(memory)Control_140CDF900(p):nullptr;return self;}
